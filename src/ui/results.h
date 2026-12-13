#ifndef RESULTS_H
#define RESULTS_H

#include "panel_action.h"

enum ResultKind { RESULT_WON, RESULT_LOST, RESULT_SURVIVAL };

struct ResultInfo {
	ResultKind kind;
	int  seconds;             // time taken / time survived
	int  oilPercent;          // oil left (won)
	int  stars;               // 1..3 (won)
	int  dropsGot, dropsTotal;
	bool lastLevel;
	int  best;                // best survival time
	bool newBest;
	int  danger;              // survival danger reached
	const char *levelName;
};

void ResultsOpen(const ResultInfo &info);
void ResultsDraw();
PanelAction ResultsKey(unsigned char key);
PanelAction ResultsSpecialKey(int key);
void        ResultsMouseMove(float wx, float wy);
PanelAction ResultsMouseClick(float wx, float wy);

#endif
