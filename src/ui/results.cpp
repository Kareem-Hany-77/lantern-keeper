#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "results.h"
#include "button_list.h"
#include "config.h"
#include "shapes.h"
#include "text.h"
#include "sound.h"
#include "decor.h"

static const float PW = 480, PH = 380;
static const float PX = (WORLD_W - PW) / 2, PY = (WORLD_H - PH) / 2;

static ResultInfo info;
static ButtonList list;
static const PanelAction *acts;

static const char *const L_NEXT[3]  = { "NEXT LEVEL", "REPLAY", "MENU" };
static const char *const L_LAST[2]  = { "REPLAY", "MENU" };
static const char *const L_RETRY[2] = { "RETRY", "MENU" };
static const PanelAction A_NEXT[3]  = { ACT_NEXT, ACT_RESTART, ACT_MENU };
static const PanelAction A_TWO[2]   = { ACT_RESTART, ACT_MENU };

void ResultsOpen(const ResultInfo &r) {
	info = r;
	int n = 2;
	const char *const *labels = L_RETRY;
	acts = A_TWO;
	if (r.kind == RESULT_WON) {
		if (!r.lastLevel) { labels = L_NEXT;  acts = A_NEXT;  n = 3; }
		else              { labels = L_LAST; }
	}
	ListInit(list, labels, n, WORLD_W / 2, PY + 46, 130, 38, 14, true);
}

// Panel heading: title font, shrunk to fit inside the panel
static void Title(float y, const char *text) {
	float size = 30, tracking = 3;
	float w = TextWidthSized(text, size, true, tracking), room = PW - 70;
	if (w > room) { size *= room / w;  tracking *= room / w; }
	DrawTextSizedCentered(WORLD_W / 2, y, text, size, true, tracking);
	DrawDivider(WORLD_W / 2, y - 14, 110);
}

static void Line(float y, const char *text, float shade = 0.9f) {
	glColor3f(shade, shade, shade);
	DrawTextCentered(WORLD_W / 2, y, text);
}

static void DrawWon() {
	char buf[64];
	glColor3f(0.45f, 0.95f, 0.55f);
	Title(PY + 328, info.lastLevel ? "ALL LEVELS COMPLETE!" : "LEVEL COMPLETE");
	glColor3f(0.65f, 0.65f, 0.72f);
	DrawTextCentered(WORLD_W / 2, PY + 303, info.levelName ? info.levelName : "", GLUT_BITMAP_HELVETICA_12);
	for (int i = 0; i < 3; i++) {
		if (i < info.stars) glColor3f(1.0f, 0.82f, 0.20f); else glColor3f(0.22f, 0.22f, 0.28f);
		DrawStar(WORLD_W / 2 + (i - 1) * 58.0f, PY + 260, 24);
	}
	sprintf(buf, "TIME      %d:%02d", info.seconds / 60, info.seconds % 60);   Line(PY + 214, buf);
	sprintf(buf, "OIL LEFT      %d%%", info.oilPercent);                        Line(PY + 188, buf);
	sprintf(buf, "OIL DROPS      %d / %d", info.dropsGot, info.dropsTotal);     Line(PY + 162, buf);
}

static void DrawLost() {
	char buf[64];
	glColor3f(1.0f, 0.45f, 0.30f);
	Title(PY + 328, "YOUR LANTERN WENT OUT");
	sprintf(buf, "The oil ran out after %d:%02d", info.seconds / 60, info.seconds % 60);   Line(PY + 266, buf);
	sprintf(buf, "Oil drops collected: %d / %d", info.dropsGot, info.dropsTotal);          Line(PY + 234, buf);
	glColor3f(0.6f, 0.6f, 0.66f);
	DrawTextCentered(WORLD_W / 2, PY + 184, "Tip: oil drops refill the lantern, and light freezes the shadows.", GLUT_BITMAP_HELVETICA_12);
}

static void DrawSurvival() {
	char buf[64];
	glColor3f(1.0f, 0.55f, 0.30f);
	sprintf(buf, "YOU SURVIVED  %d:%02d", info.seconds / 60, info.seconds % 60);
	Title(PY + 328, buf);
	if (info.newBest) { glColor3f(1.0f, 0.85f, 0.25f);  DrawTextCentered(WORLD_W / 2, PY + 272, "NEW BEST TIME!"); }
	else { sprintf(buf, "Best time: %d:%02d", info.best / 60, info.best % 60);  Line(PY + 272, buf); }
	sprintf(buf, "Danger level reached: %d", info.danger);                       Line(PY + 236, buf);
	glColor3f(0.6f, 0.6f, 0.66f);
	DrawTextCentered(WORLD_W / 2, PY + 184, "Tip: hold your light on a shadow for 4 seconds to dissolve it.", GLUT_BITMAP_HELVETICA_12);
}

void ResultsDraw() {
	DrawRectA(0, 0, WORLD_W, WORLD_H, 0, 0, 0, 0.55f);
	DrawPanel(PX, PY, PW, PH);
	if (info.kind == RESULT_WON)           DrawWon();
	else if (info.kind == RESULT_LOST)     DrawLost();
	else                                   DrawSurvival();
	ListDraw(list);
	glColor3f(0.5f, 0.5f, 0.56f);
	DrawTextCentered(WORLD_W / 2, PY + 16, "ARROWS + ENTER      R  retry      ESC  menu", GLUT_BITMAP_HELVETICA_12);
}

PanelAction ResultsKey(unsigned char key) {
	if (key == 13) { SoundPlay(SFX_CLICK);  return acts[list.sel]; }
	if (key == 'r' || key == 'R') return ACT_RESTART;
	if (key == 27) return ACT_MENU;
	return ACT_NONE;
}

PanelAction ResultsSpecialKey(int key) {
	if (key == GLUT_KEY_LEFT)  { ListStep(list, -1);  SoundPlay(SFX_CLICK); }
	if (key == GLUT_KEY_RIGHT) { ListStep(list, +1);  SoundPlay(SFX_CLICK); }
	return ACT_NONE;
}

void ResultsMouseMove(float wx, float wy) { ListHover(list, wx, wy); }

PanelAction ResultsMouseClick(float wx, float wy) {
	int i = ListClick(list, wx, wy);
	if (i >= 0) SoundPlay(SFX_CLICK);
	return (i >= 0) ? acts[i] : ACT_NONE;
}
