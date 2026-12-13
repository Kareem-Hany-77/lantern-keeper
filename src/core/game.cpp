#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glut.h>
#include "game.h"
#include "config.h"
#include "menu.h"
#include "play.h"
#include "progress.h"
#include "input.h"
#include "sound.h"

GameState gState = STATE_MENU;
GameMode  gMode  = MODE_SURVIVAL;
int       gLevel = 1;

static int winW = WINDOW_W, winH = WINDOW_H;

// window pixels -> world coordinates (y flipped)
static void ToWorld(int mx, int my, float &wx, float &wy) {
	wx = mx * WORLD_W / winW;
	wy = WORLD_H - my * WORLD_H / winH;
}

void GameInit() {
	InputInit();
	ProgressLoad();
	MenuInit();
	SoundInit();
	SoundMusic(MUSIC_THEME);            // the cave theme plays under the menu
}

void StartGame(GameMode mode, int level) {
	gMode = mode;
	gLevel = level;
	SoundMusic(mode == MODE_SURVIVAL ? MUSIC_SURVIVAL : MUSIC_THEME);
	PlayInit(mode, level);
	gState = STATE_PLAYING;
}

void GoToMenu() {
	SoundMusic(MUSIC_THEME);
	SoundMusicMood(MOOD_NORMAL);        // leaving a results panel puts the music back
	gState = STATE_MENU;
}

void GameUpdate() {
	if (gState == STATE_PLAYING) PlayUpdate();
}

void GameDraw() {
	switch (gState) {
		case STATE_MENU:         MenuDraw();        break;
		case STATE_LEVEL_SELECT: LevelSelectDraw(); break;
		case STATE_PLAYING:      PlayDraw();        break;
	}
}

// ---------- keyboard ----------
void GameKey(unsigned char key, int x, int y) {
	InputKeyDown(key);
	switch (gState) {
		case STATE_MENU:         MenuKey(key);        break;
		case STATE_LEVEL_SELECT: LevelSelectKey(key); break;
		case STATE_PLAYING:      PlayKey(key);        break;
	}
}

void GameKeyUp(unsigned char key, int x, int y) {
	InputKeyUp(key);
}

void GameSpecialKey(int key, int x, int y) {
	InputSpecialDown(key);
	if (gState == STATE_MENU)         MenuSpecialKey(key);
	if (gState == STATE_LEVEL_SELECT) LevelSelectSpecialKey(key);
	if (gState == STATE_PLAYING)      PlaySpecialKey(key);
}

void GameSpecialKeyUp(int key, int x, int y) {
	InputSpecialUp(key);
}

// ---------- mouse / window ----------
void GameMouseMove(int x, int y) {
	float wx, wy; ToWorld(x, y, wx, wy);
	if (gState == STATE_MENU)         MenuMouseMove(wx, wy);
	if (gState == STATE_LEVEL_SELECT) LevelSelectMouseMove(wx, wy);
	if (gState == STATE_PLAYING)      PlayMouseMove(wx, wy);
}

void GameMouseClick(int button, int state, int x, int y) {
	if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
	float wx, wy; ToWorld(x, y, wx, wy);
	if (gState == STATE_MENU)         MenuMouseClick(wx, wy);
	if (gState == STATE_LEVEL_SELECT) LevelSelectMouseClick(wx, wy);
	if (gState == STATE_PLAYING)      PlayMouseClick(wx, wy);
}

void GameReshape(int w, int h) {
	winW = w; winH = h;
	glViewport(0, 0, w, h);
}
