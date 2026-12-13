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

static int  frames = 0;
static bool ended = false, newBest = false;

int SurvivalDanger() {                    // rises every 20 seconds, up to 9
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
	int d = SurvivalDanger();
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

void SurvivalStatus(char *buf) {
	int s = SurvivalSeconds(), b = ProgressBestSurvival();
	sprintf(buf, "TIME %d:%02d     BEST %d:%02d     DANGER %d", s / 60, s % 60, b / 60, b % 60, SurvivalDanger());
}
