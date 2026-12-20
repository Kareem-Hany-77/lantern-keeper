#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "death_fx.h"
#include "config.h"
#include "shapes.h"
#include "sound.h"

// ---- timing (frames, 60 per second) ----
static const int   FLARE  = 30;          // the flame swells up
static const int   HOLD   = 8;           // stays big, flickering
static const int   SHRINK = 52;          // collapses
static const int   DARK   = 12;          // pitch dark
static const int   TOTAL  = FLARE + HOLD + SHRINK + DARK;

// The sound and the panel are tied to the moment the circle is biggest, so you SEE it and HEAR it together:
//   frame 0        circle starts growing, music slows and sinks underwater straight away
//   frame SFX_AT   the death sound starts (it needs ~3 frames to come out of the speakers: it lands at the peak)
//   frame IMPACT   the circle is at full size: flash + shock ring
//   frame PANEL_AT the result panel opens; the fire keeps collapsing behind it
static const int   SFX_AT   = 28;
static const int   IMPACT   = 31;
static const int   PANEL_AT = 34;
static const float PEAK   = 400.0f;      // light radius at the biggest
static const float DARK_ALPHA = 0.86f;   // how dark the cave stays under the result panel
static const int   SPARKS = 28;

static bool  active = false, finished = false;
static int   frame = 0;
static float cx = 0, cy = 0;

static float Hash(int a, int b) {
	unsigned int h = (unsigned int)a * 73856093u ^ (unsigned int)b * 19349663u;
	h ^= h >> 13;  h *= 1274126177u;  h ^= h >> 16;
	return (h & 1023) / 1023.0f;
}

void DeathFxStart(float x, float y) {
	active = true;  finished = false;  frame = 0;  cx = x;  cy = y;
	SoundMusicUnderwater(true);               // the music slows and sinks the moment the circle appears
}
void DeathFxReset() {
	active = false;  finished = false;  frame = 0;
	SoundMusicUnderwater(false);              // new run: the music comes back up
}
bool DeathFxActive()                { return active || finished; }

bool DeathFxUpdate() {
	if (!active) return false;
	frame++;
	if (frame == SFX_AT) SoundPlay(SFX_LANTERN_OUT);              // the death sound, landing on the circle's peak
	if (frame >= TOTAL) { active = false;  finished = true; }
	return frame == PANEL_AT;                                      // time to open the result panel
}

// 0..1 how strong the fire is at this moment
static float Strength() {
	if (finished) return 0.0f;
	if (frame < FLARE) { float t = (float)frame / FLARE;  return 1.0f - (1.0f - t) * (1.0f - t); }     // ease out
	if (frame < FLARE + HOLD) return 1.0f;
	if (frame < FLARE + HOLD + SHRINK) {
		float t = (float)(frame - FLARE - HOLD) / SHRINK;
		float flick = 1.0f - 0.20f * t * fabsf(sinf(frame * 1.1f));        // stutters as it dies
		return (1.0f - t * t) * flick;                                      // ease in
	}
	return 0.0f;
}

float DeathFxLightRadius(float normal) {
	if (finished) return 1.0f;
	float s = Strength();
	float wobble = (frame >= FLARE && frame < FLARE + HOLD) ? 1.0f + 0.04f * sinf(frame * 1.6f) : 1.0f;
	float r = normal + (PEAK - normal) * s;
	if (frame >= FLARE + HOLD) r = PEAK * s;                                // shrinks all the way to nothing
	r *= wobble;
	return r < 1.0f ? 1.0f : r;
}

void DeathFxDraw() {
	if (finished) { DrawRectA(0, 0, WORLD_W, WORLD_H, 0.0f, 0.0f, 0.02f, DARK_ALPHA);  return; }
	if (!active) return;

	float s = Strength();
	float R = DeathFxLightRadius(LIGHT_MIN_R);

	if (s > 0.01f) {
		// glow + white-hot core
		DrawGlow(cx, cy, R * 0.95f, R * 0.95f, 1.0f, 0.55f, 0.12f, 0.30f * s);
		DrawGlow(cx, cy, R * 0.34f, R * 0.34f, 1.0f, 0.90f, 0.62f, 0.34f * s);

		// fire corona: flame tongues all round the player
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		const int TONGUES = 18;
		for (int k = 0; k < TONGUES; k++) {
			float ang = k * 6.2831853f / TONGUES + frame * 0.012f;
			float flick = 0.65f + 0.45f * sinf(frame * 0.45f + k * 2.1f) * sinf(frame * 0.23f + k);
			float r0 = R * 0.26f, r1 = r0 + R * 0.30f * flick * s;
			float w = 0.17f;
			glBegin(GL_TRIANGLES);
			glColor4f(1.0f, 0.62f, 0.14f, 0.40f * s);
			glVertex2f(cx + cosf(ang - w) * r0, cy + sinf(ang - w) * r0);
			glVertex2f(cx + cosf(ang + w) * r0, cy + sinf(ang + w) * r0);
			glColor4f(1.0f, 0.35f, 0.05f, 0.0f);
			glVertex2f(cx + cosf(ang) * r1, cy + sinf(ang) * r1);
			glEnd();
		}

		// sparks thrown out by the flare
		for (int i = 0; i < SPARKS; i++) {
			int born = (int)(Hash(i, 1) * 18);
			int age = frame - born;
			if (age < 0 || age > 70) continue;
			float ang = Hash(i, 2) * 6.2831853f;
			float spd = 2.0f + Hash(i, 3) * 5.0f;
			float px = cx + cosf(ang) * spd * age * 0.9f;
			float py = cy + sinf(ang) * spd * age * 0.9f + age * age * 0.012f;       // drift upward as they cool
			float fade = 1.0f - age / 70.0f;
			float sz = 2.0f + Hash(i, 4) * 3.0f;
			glColor4f(1.0f, 0.55f + 0.4f * Hash(i, 5), 0.15f, 0.9f * fade * fade);
			DrawRect(px - sz / 2, py - sz / 2, sz, sz);
		}
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDisable(GL_BLEND);
	}

	if (frame < 8) DrawRectA(0, 0, WORLD_W, WORLD_H, 1.0f, 0.85f, 0.55f, 0.18f * (1.0f - frame / 8.0f));   // a quick flash as it flares
	if (frame >= IMPACT && frame < IMPACT + 7)                                                             // bigger flash on the bang
		DrawRectA(0, 0, WORLD_W, WORLD_H, 1.0f, 0.88f, 0.60f, 0.26f * (1.0f - (frame - IMPACT) / 7.0f));
	if (frame >= IMPACT && frame < IMPACT + 26) {                                                          // shock ring rushing outward
		float t = (float)(frame - IMPACT) / 26.0f;
		float r = R * 0.5f + t * PEAK * 1.25f, a = 0.75f * (1.0f - t) * (1.0f - t), th = 9.0f + 10.0f * t;
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glBegin(GL_TRIANGLE_STRIP);
		for (int i = 0; i <= 56; i++) {
			float ang = i * 6.2831853f / 56;
			glColor4f(1.0f, 0.62f, 0.18f, 0.0f);  glVertex2f(cx + cosf(ang) * (r - th), cy + sinf(ang) * (r - th));
			glColor4f(1.0f, 0.85f, 0.50f, a);     glVertex2f(cx + cosf(ang) * r,        cy + sinf(ang) * r);
		}
		glEnd();
		glBegin(GL_TRIANGLE_STRIP);
		for (int i = 0; i <= 56; i++) {
			float ang = i * 6.2831853f / 56;
			glColor4f(1.0f, 0.85f, 0.50f, a);     glVertex2f(cx + cosf(ang) * r,        cy + sinf(ang) * r);
			glColor4f(1.0f, 0.45f, 0.10f, 0.0f);  glVertex2f(cx + cosf(ang) * (r + th), cy + sinf(ang) * (r + th));
		}
		glEnd();
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDisable(GL_BLEND);
	}

	if (frame >= FLARE + HOLD + SHRINK - 6) {                                  // the last of the light is gone: settle into the dark
		float t = (float)(frame - (FLARE + HOLD + SHRINK - 6)) / (DARK + 6);
		if (t > 1.0f) t = 1.0f;
		DrawRectA(0, 0, WORLD_W, WORLD_H, 0.0f, 0.0f, 0.02f, DARK_ALPHA * t);
	}
}
