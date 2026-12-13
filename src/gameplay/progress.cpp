#include <stdio.h>
#include "progress.h"
#include "config.h"

static int  unlocked = 1;
static bool done[LEVEL_COUNT + 1];
static int  bestSurvival = 0;
static const char *FILE_NAME = "progress.dat";

static void Save() {
	FILE *f = fopen(FILE_NAME, "w");
	if (!f) return;
	fprintf(f, "%d", unlocked);
	for (int i = 1; i <= LEVEL_COUNT; i++) fprintf(f, " %d", done[i] ? 1 : 0);
	fprintf(f, " %d", bestSurvival);
	fclose(f);
}

void ProgressLoad() {
	FILE *f = fopen(FILE_NAME, "r");
	if (!f) return;
	int u = 1;
	if (fscanf(f, "%d", &u) == 1 && u >= 1 && u <= LEVEL_COUNT) unlocked = u;
	for (int i = 1; i <= LEVEL_COUNT; i++) {
		int d = 0;
		if (fscanf(f, "%d", &d) == 1) done[i] = (d != 0);
	}
	int b = 0;
	if (fscanf(f, "%d", &b) == 1 && b > 0) bestSurvival = b;
	fclose(f);
}

void ProgressComplete(int level) {
	if (level < 1 || level > LEVEL_COUNT) return;
	done[level] = true;
	if (level < LEVEL_COUNT && level + 1 > unlocked) unlocked = level + 1;
	Save();
}

void ProgressUnlockAll()          { unlocked = LEVEL_COUNT; Save(); }
bool ProgressIsUnlocked(int l)    { return l >= 1 && l <= unlocked; }
bool ProgressIsDone(int l)        { return l >= 1 && l <= LEVEL_COUNT && done[l]; }
int  ProgressHighestUnlocked()    { return unlocked; }
int  ProgressBestSurvival()       { return bestSurvival; }
void ProgressSetBestSurvival(int s) { bestSurvival = s; Save(); }
