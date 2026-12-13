#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include "pause.h"
#include "button_list.h"
#include "config.h"
#include "shapes.h"
#include "text.h"
#include "sound.h"

static ButtonList list;
static const char *const LABELS[4]    = { "RESUME", "RESTART", "SETTINGS", "MAIN MENU" };
static const PanelAction ACTIONS[4]   = { ACT_RESUME, ACT_RESTART, ACT_SETTINGS, ACT_MENU };

void PauseOpen() {
	ListInit(list, LABELS, 4, WORLD_W / 2, 425, 240, 44, 14, false);
}

static void ControlsBox() {
	static const char *what[4] = { "MOVE", "JUMP", "RESTART", "RESUME" };
	static const char *keys[4] = { "ARROWS / A D", "SPACE", "R", "P / ESC" };
	glColor3f(0.55f, 0.55f, 0.62f);
	DrawText(270, 232, "CONTROLS", GLUT_BITMAP_HELVETICA_12);
	for (int i = 0; i < 4; i++) {
		float y = 202 - i * 30;
		glColor3f(0.80f, 0.80f, 0.86f);
		DrawText(270, y + 7, what[i], GLUT_BITMAP_HELVETICA_12);
		DrawKeycap(400, y, keys[i]);
	}
}

void PauseDraw() {
	DrawRectA(0, 0, WORLD_W, WORLD_H, 0, 0, 0, 0.62f);          // dim the frozen game
	DrawPanel(230, 84, 340, 446);
	glColor3f(0.95f, 0.65f, 0.15f);
	DrawTextCentered(WORLD_W / 2, 485, "PAUSED", GLUT_BITMAP_TIMES_ROMAN_24);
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
