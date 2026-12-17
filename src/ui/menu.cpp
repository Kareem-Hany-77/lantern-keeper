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
#include "shapes.h"
#include "decor.h"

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
		menuButtons[i].y = 228 - i * 72;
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
	float t = UiTime();
	DrawMenuAmbience(t);

	DrawLantern(WORLD_W / 2, 458, 0.72f, t);                               // the lantern hanging over the title
	DrawTitleGlow(WORLD_W / 2, 368, "LANTERN KEEPER", 62, 7, t);
	DrawDivider(WORLD_W / 2, 346, 230);
	glColor3f(0.78f, 0.72f, 0.64f);
	DrawTextCentered(WORLD_W / 2, 318, "Platformer where light is your health");

	for (int i = 0; i < MENU_COUNT; i++) DrawButton(menuButtons[i], i == menuSel);

	glColor3f(0.58f, 0.54f, 0.50f);
	DrawTextCentered(WORLD_W / 2, 40, "UP / DOWN  +  ENTER      or      mouse", GLUT_BITMAP_HELVETICA_12);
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
