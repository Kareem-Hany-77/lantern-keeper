#include <stdio.h>
#include "progress.h"
#include "config.h"

static int  unlocked = 1;
static bool done[LEVEL_COUNT + 1];
static int  stars[LEVEL_COUNT + 1];
static int  bestSurvival = 0;
static const char *FILE_NAME = "progress.dat";

// File: unlocked, 10 done flags, best survival, 10 star counts
static void Save() {
	FILE *f = fopen(FILE_NAME, "w");
	if (!f) return;
	fprintf(f, "%d", unlocked);
	for (int i = 1; i <= LEVEL_COUNT; i++) fprintf(f, " %d", done[i] ? 1 : 0);
	fprintf(f, " %d", bestSurvival);
	for (int i = 1; i <= LEVEL_COUNT; i++) fprintf(f, " %d", stars[i]);
	fclose(f);
}

void ProgressLoad() {
	FILE *f = fopen(FILE_NAME, "r");
	if (!f) return;
	int v = 1;
	if (fscanf(f, "%d", &v) == 1 && v >= 1 && v <= LEVEL_COUNT) unlocked = v;
	for (int i = 1; i <= LEVEL_COUNT; i++) { if (fscanf(f, "%d", &v) == 1) done[i] = (v != 0); }
	if (fscanf(f, "%d", &v) == 1 && v > 0) bestSurvival = v;
	for (int i = 1; i <= LEVEL_COUNT; i++) { if (fscanf(f, "%d", &v) == 1 && v >= 0 && v <= 3) stars[i] = v; }
	fclose(f);
}

void ProgressComplete(int level, int s) {
	if (level < 1 || level > LEVEL_COUNT) return;
	done[level] = true;
	if (s > stars[level]) stars[level] = s;
	if (level < LEVEL_COUNT && level + 1 > unlocked) unlocked = level + 1;
	Save();
}

void ProgressUnlockAll()            { unlocked = LEVEL_COUNT; Save(); }
bool ProgressIsUnlocked(int l)      { return l >= 1 && l <= unlocked; }
bool ProgressIsDone(int l)          { return l >= 1 && l <= LEVEL_COUNT && done[l]; }
int  ProgressStars(int l)           { return (l >= 1 && l <= LEVEL_COUNT) ? stars[l] : 0; }
int ProgressStarsFor(float oilLeft) {
	if (oilLeft >= STAR3_OIL) return 3;
	if (oilLeft >= STAR2_OIL) return 2;
	return 1;
}

int  ProgressHighestUnlocked()      { return unlocked; }
int  ProgressBestSurvival()         { return bestSurvival; }
void ProgressSetBestSurvival(int s) { bestSurvival = s; Save(); }
