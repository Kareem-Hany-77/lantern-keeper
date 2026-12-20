#ifndef DEATH_FX_H
#define DEATH_FX_H

// What you see when the lantern dies: the flame flares up big around the player, flickers, then
// shrinks away into darkness - and only then does the result panel open.
//   flare (+ music goes underwater) -> death sound + shock ring + panel opens -> hold -> shrink -> dark
void  DeathFxStart(float cx, float cy);          // the lantern just ran dry; (cx, cy) = where the flame is
void  DeathFxReset();                            // new run: forget the animation
bool  DeathFxActive();                           // playing, or finished (the cave stays dark under the panel)
bool  DeathFxUpdate();                           // once per game frame; true on the ONE frame the result panel should open
                                                 // (the animation itself keeps playing behind the panel)
float DeathFxLightRadius(float normalRadius);    // the radius to hand to LightDraw while it is active
void  DeathFxDraw();                             // fire corona, sparks, flash; call right after LightDraw

#endif
