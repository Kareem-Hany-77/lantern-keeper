#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "play.h"
#include "config.h"
#include "player.h"
#include "movement.h"
#include "platform.h"
#include "background.h"
#include "objects.h"
#include "door.h"
#include "level.h"
#include "level_data.h"
#include "progress.h"
#include "enemy.h"
#include "enemy_ai.h"
#include "oil.h"
#include "light.h"
#include "overlay.h"
#include "survival.h"
#include "input.h"
#include "text.h"

static Player player;
static int    invuln = 0;          // frames of protection left after a hit
static bool   won = false;         // reached the exit door
static float  startX = 60, startY = 40;

static float LightX() { return player.x + player.w / 2; }
static float LightY() { return player.y + player.h * 0.55f; }

void PlayInit(GameMode mode, int level) {
	OilSetDrainMul(1.0f);           // survival changes these as the danger rises
	EnemiesSetSpeedMul(1.0f);
	if (mode == MODE_LEVELS) {
		LevelLoad(level, startX, startY);
	} else {
		LevelLoad(0, startX, startY);   // map 0 = survival arena
		SurvivalInit();
	}
	OilInit();
	PlayerInit(player, startX, startY);
	invuln = 0;
	won = false;
	InputReset();
}

void PlayUpdate() {
	if (won) return;
	if (OilEmpty()) {                   // lantern went out: frozen until the player chooses
		if (gMode == MODE_SURVIVAL) SurvivalFinish();
		return;
	}
	MovePlayer(player);
	ObjectsUpdate();
	int got = ObjectsCollectOil(player);
	if (got > 0) OilAdd(got * OIL_PICKUP);
	OilUpdate();

	EnemiesUpdate(player, LightX(), LightY(), OilLightRadius());
	if (invuln > 0) invuln--;
	else if (EnemiesTouchPlayer(player)) { OilAdd(-ENEMY_HIT_OIL);  invuln = HIT_INVULN; }

	if (player.y < -60) {               // fell into a pit: lose oil, restart at the start
		OilAdd(-FALL_OIL);
		PlayerInit(player, startX, startY);
		invuln = HIT_INVULN;
	}
	if (gMode == MODE_SURVIVAL) SurvivalUpdate(player);
	if (gMode == MODE_LEVELS && DoorTouched(player)) {
		won = true;
		ProgressComplete(gLevel);
	}
}

static void DrawHints() {
	if (gMode == MODE_SURVIVAL) SurvivalDrawHud();
	else {
		char buf[64];
		sprintf(buf, "LEVEL %d / %d  -  %s", gLevel, LEVEL_COUNT, LEVEL_NAMES[gLevel - 1]);
		glColor3f(0.8f, 0.8f, 0.8f);
		DrawText(15, WORLD_H - 28, buf);
	}
	glColor3f(0.5f, 0.5f, 0.5f);
	DrawText(15, WORLD_H - 50, "Arrows/AD move, SPACE jump, R restart, ESC menu", GLUT_BITMAP_HELVETICA_12);
}

void PlayDraw() {
	BackgroundDraw();
	PlatformsDraw();
	DoorDraw();
	ObjectsDraw();
	EnemiesDraw();
	bool blink = invuln > 0 && (invuln / 5) % 2 == 0;     // flicker after a hit
	if (!blink) PlayerDraw(player);

	LightDraw(LightX(), LightY(), OilLightRadius());      // darkness + light
	DoorDrawGlow();                                       // exit beacon shines through the dark
	EnemiesDrawEyes();                                    // eyes glow through the dark

	DrawHints();
	OilDrawBar();
	if (won)              OverlayWon(gLevel >= LEVEL_COUNT);
	else if (OilEmpty()) {
		if (gMode == MODE_SURVIVAL) OverlaySurvivalEnd(SurvivalSeconds(), ProgressBestSurvival(), SurvivalNewBest());
		else                        OverlayLost();
	}
}

void PlayKey(unsigned char key) {
	if (key == 27) GoToMenu();
	if (key == 'r' || key == 'R') PlayInit(gMode, gLevel);
	if (key == 13 && won && gLevel < LEVEL_COUNT) StartGame(MODE_LEVELS, gLevel + 1);
}
