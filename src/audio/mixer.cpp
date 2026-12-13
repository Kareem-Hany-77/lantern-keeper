#include <windows.h>
#include <string.h>
#include "mixer.h"

// The voice table and the mixing loop. Everything the game plays lives here:
// one looping music voice and up to eleven short effects. Each voice has a
// gain and a tone control (darken / brighten), both eased rather than snapped.

static const float LP_COEF   = 0.18f;   // one-pole pivot at about 1.4 kHz
static const float SLEW_GAIN = 1.10f;   // full-scale gain change per second
static const float SLEW_TONE = 1.60f;   // tone units per second

struct Voice {
	const short *data;      // the samples, owned by sound.cpp
	int   frames;           // how long it is
	int   channels;         // 1 (effects) or 2 (music)
	int   pos;              // where the voice is now
	float gain, gainTarget;
	float muffle, muffleTarget;   // 0..1, darkens
	float open, openTarget;       // 0..1, brightens
	float lpL, lpR;               // one-pole state, per channel
	bool  loop, active;
	int   tag;              // who started it, so it can be stopped or shaped
};

static Voice voices[MIX_MAX_VOICES];
static CRITICAL_SECTION voicesLock;
static bool lockReady = false;
static int mixBuf[MIX_CHUNK * 2];      // headroom before clamping to 16-bit

static void LockInit() {
	if (lockReady) return;
	InitializeCriticalSection(&voicesLock);
	lockReady = true;
}

static void Approach(float &value, float target, float step) {
	if (value < target) { value += step;  if (value > target) value = target; }
	else if (value > target) { value -= step;  if (value < target) value = target; }
}

bool MixerPlay(const short *samples, int frames, int channels, bool loop, float gain, int tag) {
	if (!samples || frames <= 0 || channels < 1 || channels > 2) return false;
	LockInit();
	EnterCriticalSection(&voicesLock);
	int slot = -1;
	for (int i = 0; i < MIX_MAX_VOICES && slot < 0; i++) if (!voices[i].active) slot = i;
	if (slot < 0) {                                     // no free voice: reuse an effect slot
		for (int i = 0; i < MIX_MAX_VOICES && slot < 0; i++)
			if (voices[i].tag != MIX_TAG_MUSIC) slot = i;
	}
	if (slot < 0) { LeaveCriticalSection(&voicesLock); return false; }
	Voice &v = voices[slot];
	v.data = samples;  v.frames = frames;  v.channels = channels;
	v.pos = 0;         v.loop = loop;      v.tag = tag;
	v.gain = v.gainTarget = gain;
	v.muffle = v.muffleTarget = 0.0f;
	v.open = v.openTarget = 0.0f;
	v.lpL = v.lpR = 0.0f;
	v.active = true;
	LeaveCriticalSection(&voicesLock);
	return true;
}

void MixerStopTag(int tag) {
	if (!lockReady) return;
	EnterCriticalSection(&voicesLock);
	for (int i = 0; i < MIX_MAX_VOICES; i++)
		if (voices[i].active && voices[i].tag == tag) voices[i].active = false;
	LeaveCriticalSection(&voicesLock);
}

void MixerSetGain(int tag, float gain) {
	if (gain < 0) gain = 0;
	if (gain > 1) gain = 1;
	if (!lockReady) return;
	EnterCriticalSection(&voicesLock);
	for (int i = 0; i < MIX_MAX_VOICES; i++)
		if (voices[i].active && voices[i].tag == tag) voices[i].gainTarget = gain;
	LeaveCriticalSection(&voicesLock);
}

void MixerSetShape(int tag, float muffle, float open) {
	if (muffle < 0) muffle = 0;
	if (muffle > 1) muffle = 1;
	if (open < 0) open = 0;
	if (open > 1) open = 1;
	if (!lockReady) return;
	EnterCriticalSection(&voicesLock);
	for (int i = 0; i < MIX_MAX_VOICES; i++) {
		if (!voices[i].active || voices[i].tag != tag) continue;
		voices[i].muffleTarget = muffle;
		voices[i].openTarget = open;
	}
	LeaveCriticalSection(&voicesLock);
}

void MixerMixFrames(short *out, int frames) {
	if (frames > MIX_CHUNK) frames = MIX_CHUNK;
	memset(mixBuf, 0, (size_t)frames * 2 * sizeof(int));
	LockInit();
	const float gStep = SLEW_GAIN * frames / MIX_RATE;
	const float tStep = SLEW_TONE * frames / MIX_RATE;
	EnterCriticalSection(&voicesLock);
	for (int i = 0; i < MIX_MAX_VOICES; i++) {
		Voice &v = voices[i];
		if (!v.active) continue;
		Approach(v.gain, v.gainTarget, gStep);        // eased once per block, 12 ms apart
		Approach(v.muffle, v.muffleTarget, tStep);
		Approach(v.open, v.openTarget, tStep);
		const float shape = v.open - v.muffle;        // > 0 brighter, < 0 darker
		for (int f = 0; f < frames; f++) {
			if (v.pos >= v.frames) {
				if (!v.loop) { v.active = false; break; }
				v.pos = 0;
			}
			const short *s = v.data + (size_t)v.pos * (size_t)v.channels;
			float xl = s[0] * v.gain;
			float xr = (v.channels == 2 ? s[1] : s[0]) * v.gain;
			if (shape != 0.0f) {                      // one pole, then tilt around it
				v.lpL += LP_COEF * (xl - v.lpL);
				v.lpR += LP_COEF * (xr - v.lpR);
				xl += shape * (xl - v.lpL);
				xr += shape * (xr - v.lpR);
			}
			mixBuf[f * 2]     += (int)xl;
			mixBuf[f * 2 + 1] += (int)xr;
			v.pos++;
		}
	}
	LeaveCriticalSection(&voicesLock);
	for (int i = 0; i < frames * 2; i++) {           // clamp once, after the sum
		int s = mixBuf[i];
		out[i] = (short)(s > 32767 ? 32767 : (s < -32768 ? -32768 : s));
	}
}
