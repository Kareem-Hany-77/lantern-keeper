#include <windows.h>
#include "sound.h"
#include "mixer.h"
#include "wav.h"

// Relative paths, like the other assets (assets/cave_bg.tga).
static const char *const SFX_FILES[SFX_COUNT] = {
	"assets/sounds/sfx_jump.wav",
	"assets/sounds/sfx_oil_pickup.wav",
	"assets/sounds/sfx_enemy_hit.wav",
	"assets/sounds/sfx_player_death_fall_heavy.wav",             // the loss sound: the fall, heavier
	"assets/sounds/sfx_level_win.wav",
	"assets/sounds/sfx_click.wav"
};

static const char *const MUSIC_FILES[MUSIC_COUNT] = {
	"assets/sounds/music_lantern_theme.wav",   // menu + levels
	"assets/sounds/music_survival.wav"         // survival: the same piece, faster
};

// Shortest gap between two plays of the same effect, in ms. Without it a held
// jump key or a row of pickups turns into a machine gun.
static const int MIN_GAP_MS[SFX_COUNT] = { 70, 50, 140, 400, 400, 60 };

static WavData    sfx[SFX_COUNT];
static WavData    music[MUSIC_COUNT];
static DWORD      lastPlayed[SFX_COUNT];
static float      musicGain = 1.0f;
static float      sfxGain   = 1.0f;
static MusicTrack current   = MUSIC_NONE;

// The mood is kept here so a track switch during a loss or a win starts in the
// right state instead of jumping back to full volume.
static float moodGain   = 1.0f;
static float moodMuffle = 0.0f;
static float moodOpen   = 0.0f;
static bool  underwater = false;

void SoundInit() {
	MixerInit();
	for (int i = 0; i < SFX_COUNT; i++) {
		WavLoad(SFX_FILES[i], sfx[i]);
		lastPlayed[i] = 0;
	}
	for (int i = 0; i < MUSIC_COUNT; i++) WavLoad(MUSIC_FILES[i], music[i]);
	current = MUSIC_NONE;
}

void SoundPlay(SoundId id) {
	if (id < 0 || id >= SFX_COUNT || !sfx[id].samples) return;
	DWORD now = GetTickCount();
	if (now - lastPlayed[id] < (DWORD)MIN_GAP_MS[id]) return;
	lastPlayed[id] = now;
	MixerStopTag(id + 1);                     // restart rather than layer the same effect
	MixerPlay(sfx[id].samples, sfx[id].frames, sfx[id].channels, false, sfxGain, id + 1);
}

void SoundMusic(MusicTrack track) {
	if (track == current) return;             // already playing: let it keep running
	current = track;
	MixerStopTag(MIX_TAG_MUSIC);
	if (track < 0 || track >= MUSIC_COUNT || !music[track].samples) return;
	MixerPlay(music[track].samples, music[track].frames, music[track].channels, true,
	          musicGain * moodGain, MIX_TAG_MUSIC);
	MixerSetShape(MIX_TAG_MUSIC, moodMuffle, moodOpen);
	MixerSetWater(MIX_TAG_MUSIC, underwater ? 1.0f : 0.0f);
}

void SoundMusicMood(MusicMood mood) {
	moodGain = 1.0f;  moodMuffle = 0.0f;  moodOpen = 0.0f;
	if (mood == MOOD_SINKING) { moodGain = 0.55f;  moodMuffle = 0.75f; }   // the room going quiet
	if (mood == MOOD_LIFTED)  { moodGain = 1.05f;  moodOpen   = 0.50f; }   // the light coming back
	MixerSetGain(MIX_TAG_MUSIC, musicGain * moodGain);
	MixerSetShape(MIX_TAG_MUSIC, moodMuffle, moodOpen);
}

void SoundMusicUnderwater(bool on) {
	underwater = on;
	MixerSetWater(MIX_TAG_MUSIC, on ? 1.0f : 0.0f);
}

void SoundSetMusicGain(float gain) {
	if (gain < 0) gain = 0;
	if (gain > 1) gain = 1;
	musicGain = gain;
	MixerSetGain(MIX_TAG_MUSIC, musicGain * moodGain);
}

void SoundSetSfxGain(float gain) {
	if (gain < 0) gain = 0;
	if (gain > 1) gain = 1;
	sfxGain = gain;
	for (int i = 0; i < SFX_COUNT; i++) MixerSetGain(i + 1, sfxGain);   // effects already playing
}
