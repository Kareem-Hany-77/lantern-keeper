#ifndef HIT_FX_H
#define HIT_FX_H

#include "player.h"

// What you feel when an enemy hits you: a push back, a little hop and a red flash.
void HitFxReset();
void HitFxTrigger(Player &p, float enemyCenterX);   // call once when a hit lands
void HitFxUpdate();                                 // once per game frame
void HitFxDraw();                                   // red flash over the screen

#endif
