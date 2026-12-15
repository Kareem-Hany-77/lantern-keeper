#ifndef BOSS_H
#define BOSS_H

#include "player.h"

void BossInit();
void BossUpdate(const Player &p, float lx, float ly, float lr);
void BossDraw();
void BossDrawGlow();         // glowing eyes, telegraph aura, and bolts (drawn over darkness)
void BossDrawHud();          // boss health bar at the bottom border
bool BossHitPlayer(const Player &p, float &hitFromX);
bool BossIsDefeated();

#endif
