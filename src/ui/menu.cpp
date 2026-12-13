#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdlib.h>
#include "menu.h"
#include "game.h"
#include "config.h"
#include "ui.h"
#include "text.h"
#include "sound.h"

static Button menuButtons[2];
static int menuSel = 0;

void MenuInit() {
	menuButtons[0].label = "SURVIVAL";
	menuButtons[1].label = "LEVELS";
	for (int i = 0; i < 2; i++) {
		menuButtons[i].w = 260; menuButtons[i].h = 60;
		menuButtons[i].x = WORLD_W / 2 - 130;
		menuButtons[i].y = 300 - i * 90;
	}
	LevelSelectInit();
}

static void MenuActivate(int i) {
	SoundPlay(SFX_CLICK);
	if (i == 0) StartGame(MODE_SURVIVAL, 0);
	else        LevelSelectOpen();
}

void MenuDraw() {
	glColor3f(0.95f, 0.65f, 0.15f);
	DrawTextCentered(WORLD_W / 2, 480, "LANTERN KEEPER", GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.6f, 0.6f, 0.65f);
	DrawTextCentered(WORLD_W / 2, 440, "Platformer where light is your health");

	for (int i = 0; i < 2; i++) DrawButton(menuButtons[i], i == menuSel);

	glColor3f(0.5f, 0.5f, 0.5f);
	DrawTextCentered(WORLD_W / 2, 60, "UP/DOWN + ENTER  or  mouse");
}

void MenuKey(unsigned char key) {
	if (key == 13) MenuActivate(menuSel);          // ENTER
	if (key == 27) exit(0);                        // ESC
}

void MenuSpecialKey(int key) {
	if (key == GLUT_KEY_UP || key == GLUT_KEY_DOWN) { menuSel = (menuSel + 1) % 2;  SoundPlay(SFX_CLICK); }
}

void MenuMouseMove(float wx, float wy) {
	for (int i = 0; i < 2; i++)
		if (PointInButton(menuButtons[i], wx, wy)) menuSel = i;
}

void MenuMouseClick(float wx, float wy) {
	for (int i = 0; i < 2; i++)
		if (PointInButton(menuButtons[i], wx, wy)) MenuActivate(i);
}
