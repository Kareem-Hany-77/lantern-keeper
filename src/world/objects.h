#ifndef OBJECTS_H
#define OBJECTS_H

#include "player.h"

const int MAX_OIL_DROPS = 32;

void ObjectsClear();
int  ObjectsOilCount();                    // drops still on the map
void ObjectAddOil(float x, float y);       // x, y = centre of the drop
void ObjectsUpdate();                      // bobbing animation
// Oil is drawn before the darkness. With hideInDark the drops vanish unless they are close to
// the light centre (lx, ly), so in survival you have to search for them.
void ObjectsDraw(float lx, float ly, float lr, bool hideInDark);
int  ObjectsCollectOil(const Player &p);   // returns how many drops the player just touched

#endif
