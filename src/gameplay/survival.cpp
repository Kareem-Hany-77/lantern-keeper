#include <windows.h>
#include <gl/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "survival.h"
#include "config.h"
#include "spawner.h"
#include "enemy.h"
#include "enemy_ai.h"
#include "oil.h"
#include "progress.h"
#include "text.h"

static int  frames = 0;
static bool ended = false, newBest = false;

static int Danger() {                    // rises every 20 seconds, up to 9
	int d = frames / 1200;
	return (d > 9) ? 9 : d;
}

void SurvivalInit() {
	frames = 0;  ended = false;  newBest = false;
	srand((unsigned int)time(0));
	SpawnerInit();
}

void SurvivalUpdate(const Player &p) {
	if (ended) return;
	frames++;
	int d = Danger();
	OilSetDrainMul(1.0f + 0.12f * d);    // the lantern burns faster
	EnemiesSetSpeedMul(1.0f + 0.07f * d);// enemies move faster
	SpawnerUpdate(p, d);
	EnemiesPurgeFrozen(DISSOLVE_FRAMES); // light them long enough and they dissolve
}

int  SurvivalSeconds() { return frames / 60; }
bool SurvivalNewBest() { return newBest; }

void SurvivalFinish() {
	if (ended) return;
	ended = true;
	if (SurvivalSeconds() > ProgressBestSurvival()) {
		ProgressSetBestSurvival(SurvivalSeconds());
		newBest = true;
	}
}

void SurvivalDrawHud() {
	char buf[96];
	int s = SurvivalSeconds(), b = ProgressBestSurvival();
	sprintf(buf, "SURVIVAL   TIME %d:%02d   BEST %d:%02d   DANGER %d", s / 60, s % 60, b / 60, b % 60, Danger());
	glColor3f(0.8f, 0.8f, 0.8f);
	DrawText(15, WORLD_H - 28, buf);
}
