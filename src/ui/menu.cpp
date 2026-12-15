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
#include "settings_panel.h"

const int MENU_COUNT = 3;
static Button menuButtons[MENU_COUNT];
static int menuSel = 0;
static bool inSettings = false;       // the settings panel is open over the menu

void MenuInit() {
	menuButtons[0].label = "SURVIVAL";
	menuButtons[1].label = "LEVELS";
	menuButtons[2].label = "SETTINGS";
	for (int i = 0; i < MENU_COUNT; i++) {
		menuButtons[i].w = 260; menuButtons[i].h = 54;
		menuButtons[i].x = WORLD_W / 2 - 130;
		menuButtons[i].y = 295 - i * 78;
	}
	LevelSelectInit();
}

static void MenuActivate(int i) {
	SoundPlay(SFX_CLICK);
	if (i == 0)      StartGame(MODE_SURVIVAL, 0);
	else if (i == 1) LevelSelectOpen();
	else           { inSettings = true;  SettingsPanelOpen(); }
}

void MenuDraw() {
	glColor3f(0.95f, 0.65f, 0.15f);
	DrawTextCentered(WORLD_W / 2, 445, "LANTERN KEEPER", GLUT_BITMAP_TIMES_ROMAN_24);
	glColor3f(0.6f, 0.6f, 0.65f);
	DrawTextCentered(WORLD_W / 2, 410, "Platformer where light is your health");

	for (int i = 0; i < MENU_COUNT; i++) DrawButton(menuButtons[i], i == menuSel);

	glColor3f(0.5f, 0.5f, 0.5f);
	DrawTextCentered(WORLD_W / 2, 55, "UP/DOWN + ENTER  or  mouse");
	if (inSettings) SettingsPanelDraw();
}

void MenuKey(unsigned char key) {
	if (inSettings) { if (SettingsPanelKey(key)) inSettings = false;  return; }
	if (key == 13) MenuActivate(menuSel);          // ENTER
	if (key == 27) exit(0);                        // ESC
}

void MenuSpecialKey(int key) {
	if (inSettings) { if (SettingsPanelSpecialKey(key)) inSettings = false;  return; }
	if (key == GLUT_KEY_UP)   { menuSel = (menuSel + MENU_COUNT - 1) % MENU_COUNT;  SoundPlay(SFX_CLICK); }
	if (key == GLUT_KEY_DOWN) { menuSel = (menuSel + 1) % MENU_COUNT;               SoundPlay(SFX_CLICK); }
}

void MenuMouseMove(float wx, float wy) {
	if (inSettings) { SettingsPanelMouseMove(wx, wy);  return; }
	for (int i = 0; i < MENU_COUNT; i++)
		if (PointInButton(menuButtons[i], wx, wy)) menuSel = i;
}

void MenuMouseClick(float wx, float wy) {
	if (inSettings) { if (SettingsPanelMouseClick(wx, wy)) inSettings = false;  return; }
	for (int i = 0; i < MENU_COUNT; i++)
		if (PointInButton(menuButtons[i], wx, wy)) MenuActivate(i);
}
