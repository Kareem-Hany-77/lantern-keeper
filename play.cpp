#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <stdio.h>
#include "play.h"
#include "config.h"
#include "player.h"
#include "movement.h"
#include "platform.h"
#include "input.h"
#include "text.h"

static Player player;

void PlayInit(GameMode mode, int level) {
	PlatformsLoadTest();            // later: LevelLoad(level) / survival room
	PlayerInit(player, 60, 60);     // standing on the floor
	InputReset();
}

void PlayUpdate() {
	MovePlayer(player);
	// later: oil, light, enemies, pickups
}

void PlayDraw() {
	PlatformsDraw();
	PlayerDraw(player);

	char buf[32];
	if (gMode == MODE_SURVIVAL) sprintf(buf, "SURVIVAL");
	else                        sprintf(buf, "LEVEL %d / %d", gLevel, LEVEL_COUNT);
	glColor3f(0.8f, 0.8f, 0.8f);
	DrawText(15, WORLD_H - 28, buf);
	glColor3f(0.5f, 0.5f, 0.5f);
	DrawText(15, WORLD_H - 50, "Arrows/AD move, SPACE jump, R restart, ESC menu",
	         GLUT_BITMAP_HELVETICA_12);
}

void PlayKey(unsigned char key) {
	if (key == 27) GoToMenu();
	if (key == 'r' || key == 'R') PlayInit(gMode, gLevel);
}
