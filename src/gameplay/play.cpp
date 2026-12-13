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
#include "enemy.h"
#include "enemy_ai.h"
#include "oil.h"
#include "light.h"
#include "input.h"
#include "text.h"

static Player player;
static int    invuln = 0;       // frames of protection left after an enemy hit

static float LightX() { return player.x + player.w / 2; }
static float LightY() { return player.y + player.h * 0.55f; }

void PlayInit(GameMode mode, int level) {
	PlatformsLoadTest();            // later: LevelLoad(level) / survival room
	ObjectsLoadTest();
	EnemiesLoadTest();
	OilInit();
	PlayerInit(player, 60, 60);     // standing on the floor
	invuln = 0;
	InputReset();
}

void PlayUpdate() {
	if (OilEmpty()) return;         // lantern went out: frozen until restart
	MovePlayer(player);
	ObjectsUpdate();
	int got = ObjectsCollectOil(player);
	if (got > 0) OilAdd(got * OIL_PICKUP);
	OilUpdate();

	EnemiesUpdate(player, LightX(), LightY(), OilLightRadius());
	if (invuln > 0) invuln--;
	else if (EnemiesTouchPlayer(player)) {
		OilAdd(-ENEMY_HIT_OIL);     // a hit costs oil
		invuln = HIT_INVULN;
	}
}

static void DrawHints() {
	char buf[32];
	if (gMode == MODE_SURVIVAL) sprintf(buf, "SURVIVAL");
	else                        sprintf(buf, "LEVEL %d / %d", gLevel, LEVEL_COUNT);
	glColor3f(0.8f, 0.8f, 0.8f);
	DrawText(15, WORLD_H - 28, buf);
	glColor3f(0.5f, 0.5f, 0.5f);
	DrawText(15, WORLD_H - 50, "Arrows/AD move, SPACE jump, R restart, ESC menu",
	         GLUT_BITMAP_HELVETICA_12);
	DrawText(15, WORLD_H - 66, "Shadow creatures freeze in your light - they hurt you in the dark",
	         GLUT_BITMAP_HELVETICA_12);
}

void PlayDraw() {
	BackgroundDraw();
	PlatformsDraw();
	ObjectsDraw();
	EnemiesDraw();
	bool blink = invuln > 0 && (invuln / 5) % 2 == 0;     // flicker after a hit
	if (!blink) PlayerDraw(player);

	LightDraw(LightX(), LightY(), OilLightRadius());      // darkness + light
	EnemiesDrawEyes();                                    // eyes glow through the dark

	DrawHints();
	OilDrawBar();

	if (OilEmpty()) {
		glColor3f(1.0f, 0.45f, 0.30f);
		DrawTextCentered(WORLD_W / 2, WORLD_H / 2 + 20, "YOUR LANTERN WENT OUT", GLUT_BITMAP_TIMES_ROMAN_24);
		glColor3f(0.8f, 0.8f, 0.8f);
		DrawTextCentered(WORLD_W / 2, WORLD_H / 2 - 15, "R = retry     ESC = menu");
	}
}

void PlayKey(unsigned char key) {
	if (key == 27) GoToMenu();
	if (key == 'r' || key == 'R') PlayInit(gMode, gLevel);
}
