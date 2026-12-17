#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "pause.h"
#include "button_list.h"
#include "config.h"
#include "shapes.h"
#include "text.h"
#include "sound.h"
#include "decor.h"

static const float PW = 340, PH = 430;
static const float PX = WORLD_W / 2 - PW / 2, PY = WORLD_H / 2 - PH / 2;

static ButtonList list;
static const char *const LABELS[4]    = { "RESUME", "RESTART", "SETTINGS", "MAIN MENU" };
static const PanelAction ACTIONS[4]   = { ACT_RESUME, ACT_RESTART, ACT_SETTINGS, ACT_MENU };

void PauseOpen() {
	ListInit(list, LABELS, 4, WORLD_W / 2, PY + PH - 106, 230, 38, 8, false);
}

static void ControlsBox() {
	static const char *what[4] = { "MOVE", "JUMP", "RESTART", "RESUME" };
	static const char *keys[4] = { "ARROWS / A D", "SPACE", "R", "P / ESC" };
	DrawDivider(PX + PW / 2, PY + 164, PW / 2 - 28);
	glColor3f(0.80f, 0.62f, 0.32f);
	DrawTextSized(PX + 36, PY + 140, "CONTROLS", 15, true, 2);
	for (int i = 0; i < 4; i++) {
		float y = PY + 102 - i * 28;
		glColor3f(0.80f, 0.80f, 0.86f);
		DrawText(PX + 36, y + 7, what[i], GLUT_BITMAP_HELVETICA_12);
		DrawKeycap(PX + 168, y, keys[i]);
	}
}

void PauseDraw() {
	DrawRectA(0, 0, WORLD_W, WORLD_H, 0, 0, 0, 0.62f);          // dim the frozen game
	DrawPanel(PX, PY, PW, PH);
	glColor3f(1.0f, 0.72f, 0.25f);
	DrawTextSizedCentered(WORLD_W / 2, PY + PH - 48, "PAUSED", 32, true, 4);
	DrawDivider(WORLD_W / 2, PY + PH - 60, 90);
	ListDraw(list);
	ControlsBox();
}

PanelAction PauseKey(unsigned char key) {
	if (key == 27 || key == 'p' || key == 'P') return ACT_RESUME;
	if (key == 'r' || key == 'R') return ACT_RESTART;
	if (key == 13) { SoundPlay(SFX_CLICK);  return ACTIONS[list.sel]; }
	return ACT_NONE;
}

PanelAction PauseSpecialKey(int key) {
	if (key == GLUT_KEY_UP)   { ListStep(list, -1);  SoundPlay(SFX_CLICK); }
	if (key == GLUT_KEY_DOWN) { ListStep(list, +1);  SoundPlay(SFX_CLICK); }
	return ACT_NONE;
}

void PauseMouseMove(float wx, float wy) { ListHover(list, wx, wy); }

PanelAction PauseMouseClick(float wx, float wy) {
	int i = ListClick(list, wx, wy);
	if (i >= 0) SoundPlay(SFX_CLICK);
	return (i >= 0) ? ACTIONS[i] : ACT_NONE;
}
