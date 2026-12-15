#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "loading.h"
#include "config.h"
#include "texture.h"
#include "shapes.h"
#include "text.h"
#include "window.h"

// ---- tuning ----
static const int   MIN_MS      = 2400;     // the bar takes at least this long; with the hold and fade the
                                           // screen is always up for 3+ seconds
static const int   START_DELAY = 4;        // frames before the first step (lets the picture appear)
static const int   FADE_IN     = 24;       // from black
static const int   HOLD        = 20;       // bar full, picture stays
static const int   FADE_OUT    = 25;       // to black, then the menu
static const float EASE        = 0.10f;    // how fast the bar chases its target

// bar layout, for a 540-pixel-tall window (scaled to the real window height)
static const float BAR_W = 486, BAR_H = 15, BAR_Y = 63;

static const LoadStep *steps = 0;
static int   stepCount = 0, nextStep = 0;
static void (*onDone)() = 0;
static int   frame = 0, fullFrame = -1;    // fullFrame = frame the bar reached 100%
static DWORD startTick = 0;
static float shown = 0;                    // 0..1 what the bar currently displays
static unsigned int pic = 0;
static float picAspect = 16.0f / 9.0f;

void LoadingStart(const LoadStep *s, int count, void (*done)()) {
	steps = s;  stepCount = count;  onDone = done;
	nextStep = 0;  frame = 0;  fullFrame = -1;  shown = 0;  startTick = 0;
	// assets/loading.jpg: the picture the player sees. Missing file -> plain dark screen.
	pic = TexturePictureLoad("assets/loading.jpg", 1024, 512, &picAspect);
	if (!pic) pic = TexturePictureLoad("assets/loading.bmp", 1024, 512, &picAspect);
}

void LoadingUpdate() {
	frame++;
	if (!startTick) startTick = GetTickCount();
	if (frame >= START_DELAY && nextStep < stepCount) steps[nextStep++]();

	float real = stepCount ? (float)nextStep / stepCount : 1.0f;
	float timed = (float)(GetTickCount() - startTick) / MIN_MS;     // real time, so it is not frame-rate dependent
	float target = real < timed ? real : timed;
	if (target > 1.0f) target = 1.0f;
	shown += (target - shown) * EASE;
	if (target >= 1.0f && shown > 0.995f) shown = 1.0f;

	if (shown >= 1.0f && fullFrame < 0) fullFrame = frame;
	if (fullFrame >= 0 && frame - fullFrame >= HOLD + FADE_OUT) {
		void (*cb)() = onDone;
		onDone = 0;
		if (cb) cb();
	}
}

// The picture covers the whole window (cropping a little if the window is not its shape)
static void DrawPicture(float w, float h) {
	if (!pic) {                                         // no picture: just the name
		glColor3f(0.96f, 0.85f, 0.65f);
		DrawTextCentered(w / 2, h / 2 + 20, "LANTERN KEEPER", GLUT_BITMAP_TIMES_ROMAN_24);
		return;
	}
	float u0 = 0, u1 = 1, v0 = 0, v1 = 1;
	float winAspect = w / h;
	if (winAspect > picAspect) { float f = picAspect / winAspect;  v0 = (1 - f) / 2;  v1 = 1 - v0; }   // too wide: crop top/bottom
	else                       { float f = winAspect / picAspect;  u0 = (1 - f) / 2;  u1 = 1 - u0; }   // too narrow: crop sides
	glColor3f(1, 1, 1);
	TextureOn(pic);
	glBegin(GL_QUADS);
		glTexCoord2f(u0, v0);  glVertex2f(0, 0);
		glTexCoord2f(u1, v0);  glVertex2f(w, 0);
		glTexCoord2f(u1, v1);  glVertex2f(w, h);
		glTexCoord2f(u0, v1);  glVertex2f(0, h);
	glEnd();
	TextureOff();
}

// Yellow bar: dark track, amber fill that brightens upwards, thin gold outline, glow at the tip
static void DrawBar(float x, float y, float bw, float bh, float t) {
	float o = bh / 8;                                                              // outline thickness
	DrawRectA(x - 6, y - 6, bw + 12, bh + 12, 0, 0, 0.03f, 0.55f);                 // dim backing so it reads on any picture
	glColor3f(0.20f, 0.21f, 0.27f);
	DrawRect(x, y, bw, bh);                                                        // track
	float w = bw * t;
	if (w > 0) {
		glBegin(GL_QUADS);                                                         // vertical gradient fill
			glColor3f(0.80f, 0.45f, 0.18f);  glVertex2f(x,     y);
			glColor3f(0.80f, 0.45f, 0.18f);  glVertex2f(x + w, y);
			glColor3f(1.00f, 0.82f, 0.30f);  glVertex2f(x + w, y + bh);
			glColor3f(1.00f, 0.82f, 0.30f);  glVertex2f(x,     y + bh);
		glEnd();
		DrawRectA(x, y + bh - 4 * o / 2, w, o, 1, 1, 0.85f, 0.45f);                // shine
		DrawRectA(x + w - 10, y - 3, 14, bh + 6, 1.0f, 0.85f, 0.35f, 0.30f);       // glow at the tip
	}
	glColor3f(0.93f, 0.68f, 0.28f);                                                // outline
	DrawRect(x - o, y + bh, bw + 2 * o, o);
	DrawRect(x - o, y - o,  bw + 2 * o, o);
	DrawRect(x - o, y - o,  o, bh + 2 * o);
	DrawRect(x + bw, y - o, o, bh + 2 * o);
}

void LoadingDraw() {
	WindowFullViewport();                               // the whole window, not just the 4:3 game area
	float w = (float)WindowWidth(), h = (float)WindowHeight();
	float s = h / WORLD_H;                              // everything scales with the window height

	DrawPicture(w, h);
	float bw = BAR_W * s, bh = BAR_H * s;
	DrawBar((w - bw) / 2, BAR_Y * s, bw, bh, shown);

	static const char *dots[] = { "loading", "loading.", "loading..", "loading..." };
	glColor3f(0.96f, 0.85f, 0.65f);
	DrawTextCentered(w / 2, BAR_Y * s - 26, shown >= 1.0f ? "ready" : dots[(frame / 18) % 4]);

	float black = 0;                                    // fade from / to black
	if (frame < FADE_IN) black = 1.0f - (float)frame / FADE_IN;
	if (fullFrame >= 0 && frame - fullFrame > HOLD) black = (float)(frame - fullFrame - HOLD) / FADE_OUT;
	if (black > 0) DrawRectA(0, 0, w, h, 0, 0, 0, black > 1 ? 1 : black);

	WindowGameViewport();
}
