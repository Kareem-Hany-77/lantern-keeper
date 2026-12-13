#ifndef OBJECTS_H
#define OBJECTS_H

#include "player.h"

const int MAX_OIL_DROPS = 32;

void ObjectsClear();
int  ObjectsOilCount();                    // drops still on the map
void ObjectAddOil(float x, float y);       // x, y = centre of the drop
void ObjectsLoadTest();                    // temporary test drops (levels replace this)
void ObjectsUpdate();                      // bobbing animation
void ObjectsDraw();
int  ObjectsCollectOil(const Player &p);   // returns how many drops the player just touched

#endif
