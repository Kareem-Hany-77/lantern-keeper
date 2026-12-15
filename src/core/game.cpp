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
#include "settings.h"
#include "window.h"
#include "settings_panel.h"
#include "video.h"
#include "loading.h"
#include "background.h"
#include "platform.h"

GameState gState = STATE_LOADING;
GameMode  gMode  = MODE_SURVIVAL;
int       gLevel = 1;

// window pixels -> world coordinates (also handles the letterbox and fullscreen)
static void ToWorld(int mx, int my, float &wx, float &wy) { WindowToWorld(mx, my, wx, wy); }

// Startup work, one step per frame under the loading screen (bar = how many are done)
static void StepSaves()  { ProgressLoad();  SettingsLoad();  if (SettingsFullscreen()) WindowSetFullscreen(true); }
static void StepMenu()   { MenuInit(); }
static void StepSound()  { SoundInit(); }              // decodes every wav: the slow one
static void StepApply()  { SettingsApply(); }          // saved volumes (needs the sound system running)
static void StepArt()    { BackgroundPreload();  PlatformsPreload(); }

static void LoadingDone() {
	SoundMusic(MUSIC_THEME);            // the cave theme plays under the menu
	gState = STATE_MENU;
}

void GameInit() {
	static const LoadStep steps[] = { StepSaves, StepMenu, StepSound, StepApply, StepArt };
	InputInit();
	gState = STATE_LOADING;
	LoadingStart(steps, sizeof(steps) / sizeof(steps[0]), LoadingDone);
}

// Starts the run itself (gMode / gLevel are already set)
static void BeginGame() {
	SoundMusic(gMode == MODE_SURVIVAL ? MUSIC_SURVIVAL : MUSIC_THEME);
	PlayInit(gMode, gLevel);
	gState = STATE_PLAYING;
}

// Level 1 opens with the intro video; when it ends (or is skipped) the level begins.
void StartGame(GameMode mode, int level) {
	gMode = mode;
	gLevel = level;
	if (mode == MODE_LEVELS && level == 1 && VideoPlay(VIDEO_INTRO, BeginGame)) {
		gState = STATE_VIDEO;
		return;
	}
	BeginGame();
}

void GoToMenu() {
	SoundMusic(MUSIC_THEME);
	SoundMusicMood(MOOD_NORMAL);        // leaving a results panel puts the music back
	gState = STATE_MENU;
}

void GameUpdate() {
	if (gState == STATE_PLAYING) PlayUpdate();
	if (gState == STATE_VIDEO)   VideoUpdate();
	if (gState == STATE_LOADING) LoadingUpdate();
}

void GameDraw() {
	if (gState != STATE_LOADING && gState != STATE_VIDEO && WindowHasBars()) {
		WindowFullViewport();
		BackgroundDrawFill(WindowWidth(), WindowHeight());      // no black bars on a wide screen
		WindowGameViewport();
	}
	switch (gState) {
		case STATE_MENU:         MenuDraw();        break;
		case STATE_LEVEL_SELECT: LevelSelectDraw(); break;
		case STATE_PLAYING:      PlayDraw();        break;
		case STATE_VIDEO:        VideoDraw();       break;
		case STATE_LOADING:      LoadingDraw();     break;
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
	if (key == GLUT_KEY_F11) { SettingsSetFullscreen(!SettingsFullscreen());  return; }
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
	if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) SettingsPanelMouseRelease();   // let go of a volume bar
	if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
	float wx, wy; ToWorld(x, y, wx, wy);
	if (gState == STATE_MENU)         MenuMouseClick(wx, wy);
	if (gState == STATE_LEVEL_SELECT) LevelSelectMouseClick(wx, wy);
	if (gState == STATE_PLAYING)      PlayMouseClick(wx, wy);
}

void GameMouseDrag(int x, int y) {          // mouse moved with a button held
	float wx, wy; ToWorld(x, y, wx, wy);
	SettingsPanelMouseDrag(wx, wy);
}

void GameReshape(int w, int h) {
	WindowOnReshape(w, h);
}
