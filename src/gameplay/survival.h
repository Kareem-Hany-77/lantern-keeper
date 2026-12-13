#ifndef SURVIVAL_H
#define SURVIVAL_H

#include "player.h"

void SurvivalInit();
void SurvivalUpdate(const Player &p);   // difficulty, spawning, dissolving frozen enemies
void SurvivalFinish();                  // call when the lantern goes out (saves the best time)
void SurvivalDrawHud();                 // time / best / danger text
int  SurvivalSeconds();
bool SurvivalNewBest();

#endif
