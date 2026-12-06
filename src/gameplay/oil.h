#ifndef OIL_H
#define OIL_H

void  OilInit();
void  OilUpdate();              // drains a little every frame
void  OilAdd(float amount);
bool  OilEmpty();
float OilLevel();               // 0..1
float OilLightRadius();         // light radius that matches the current oil
void  OilDrawBar();             // oil bar at the top right (moves to the HUD later)

#endif
