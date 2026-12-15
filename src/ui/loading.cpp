#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "loading.h"
#include "config.h"
#include "texture.h"
#include "shapes.h"
#include "text.h"

// ---- tuning ----
static const int   MIN_FRAMES  = 170;      // the screen stays at least ~2.8 s so it can be seen
static const int   START_DELAY = 4;        // frames before the first step (lets the picture appear)
static const int   FADE_IN     = 24;       // from black
static const int   HOLD        = 30;       // bar full, picture stays
static const int   FADE_OUT    = 30;       // to black, then the menu
static const float EASE        = 0.10f;    // how fast the bar chases its target

// bar layout (world units)
static const float BAR_X = 130, BAR_Y = 70, BAR_W = 540, BAR_H = 16;

static const LoadStep *steps = 0;
static int   stepCount = 0, nextStep = 0;
static void (*onDone)() = 0;
static int   frame = 0, fullFrame = -1;    // fullFrame = frame the bar reached 100%
static float shown = 0;                    // 0..1 what the bar currently displays
static unsigned int pic = 0;

void LoadingStart(const LoadStep *s, int count, void (*done)()) {
	steps = s;  stepCount = count;  onDone = done;
	nextStep = 0;  frame = 0;  fullFrame = -1;  shown = 0;
	// assets/loading.jpg: the picture the player sees. Missing file -> plain dark screen.
	pic = TexturePictureLoad("assets/loading.jpg", 1024, 512);
	if (!pic) pic = TexturePictureLoad("assets/loading.bmp", 1024, 512);
}

void LoadingUpdate() {
	frame++;
	if (frame >= START_DELAY && nextStep < stepCount) steps[nextStep++]();

	float real = stepCount ? (float)nextStep / stepCount : 1.0f;
	float timed = (float)frame / MIN_FRAMES;           // also slows the bar if loading is instant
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

static void DrawPicture() {
	if (!pic) {                                         // no picture: just the name
		glColor3f(0.96f, 0.85f, 0.65f);
		DrawTextCentered(WORLD_W / 2, WORLD_H / 2 + 20, "LANTERN KEEPER", GLUT_BITMAP_TIMES_ROMAN_24);
		return;
	}
	// the picture is 16:9 and the screen 4:3: show the middle 75% so nothing is stretched
	const float u0 = 0.125f, u1 = 0.875f;
	glColor3f(1, 1, 1);
	TextureOn(pic);
	glBegin(GL_QUADS);
		glTexCoord2f(u0, 0);  glVertex2f(0,       0);
		glTexCoord2f(u1, 0);  glVertex2f(WORLD_W, 0);
		glTexCoord2f(u1, 1);  glVertex2f(WORLD_W, WORLD_H);
		glTexCoord2f(u0, 1);  glVertex2f(0,       WORLD_H);
	glEnd();
	TextureOff();
}

// Yellow bar: dark track, amber fill that brightens upwards, thin gold outline, glow at the tip
static void DrawBar(float t) {
	DrawRectA(BAR_X - 6, BAR_Y - 6, BAR_W + 12, BAR_H + 12, 0, 0, 0.03f, 0.55f);   // dim backing so it reads on any picture
	glColor3f(0.20f, 0.21f, 0.27f);
	DrawRect(BAR_X, BAR_Y, BAR_W, BAR_H);                                          // track
	float w = BAR_W * t;
	if (w > 0) {
		glBegin(GL_QUADS);                                                         // vertical gradient fill
			glColor3f(0.80f, 0.45f, 0.18f);  glVertex2f(BAR_X,     BAR_Y);
			glColor3f(0.80f, 0.45f, 0.18f);  glVertex2f(BAR_X + w, BAR_Y);
			glColor3f(1.00f, 0.82f, 0.30f);  glVertex2f(BAR_X + w, BAR_Y + BAR_H);
			glColor3f(1.00f, 0.82f, 0.30f);  glVertex2f(BAR_X,     BAR_Y + BAR_H);
		glEnd();
		DrawRectA(BAR_X, BAR_Y + BAR_H - 4, w, 2, 1, 1, 0.85f, 0.45f);            // shine
		DrawRectA(BAR_X + w - 10, BAR_Y - 3, 14, BAR_H + 6, 1.0f, 0.85f, 0.35f, 0.30f);   // glow at the tip
	}
	glColor3f(0.93f, 0.68f, 0.28f);                                                // outline
	DrawRect(BAR_X - 2, BAR_Y + BAR_H, BAR_W + 4, 2);
	DrawRect(BAR_X - 2, BAR_Y - 2,     BAR_W + 4, 2);
	DrawRect(BAR_X - 2, BAR_Y - 2,     2, BAR_H + 4);
	DrawRect(BAR_X + BAR_W, BAR_Y - 2, 2, BAR_H + 4);
}

void LoadingDraw() {
	DrawPicture();
	DrawBar(shown);

	static const char *dots[] = { "loading", "loading.", "loading..", "loading..." };
	glColor3f(0.96f, 0.85f, 0.65f);
	DrawTextCentered(WORLD_W / 2, BAR_Y - 28, shown >= 1.0f ? "ready" : dots[(frame / 18) % 4]);

	float black = 0;                                    // fade from / to black
	if (frame < FADE_IN) black = 1.0f - (float)frame / FADE_IN;
	if (fullFrame >= 0 && frame - fullFrame > HOLD) black = (float)(frame - fullFrame - HOLD) / FADE_OUT;
	if (black > 0) DrawRectA(0, 0, WORLD_W, WORLD_H, 0, 0, 0, black > 1 ? 1 : black);
}
