#ifndef SURVIVAL_H
#define SURVIVAL_H

#include "player.h"

void SurvivalInit();
void SurvivalUpdate(const Player &p);   // difficulty, spawning, dissolving frozen enemies
void SurvivalFinish();                  // call when the lantern goes out (saves the best time)
void SurvivalStatus(char *buf);          // "TIME 1:23   BEST 2:10   DANGER 4"
int  SurvivalDanger();
int  SurvivalSeconds();
bool SurvivalNewBest();

#endif
