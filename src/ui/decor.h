#ifndef DECOR_H
#define DECOR_H

// Atmosphere for the menu-type screens: warm light, drifting embers, dark corners, a lantern icon.

float UiTime();                                                 // seconds since the game started (for animation)
void  DrawVignette(float strength);                             // darkens the edges of the screen
void  DrawEmbers(float time);                                   // sparks drifting up through the cave
void  DrawLantern(float cx, float cy, float scale, float time); // the lantern icon; (cx, cy) = centre of its glass
void  DrawDivider(float cx, float y, float halfWidth);          // thin gold line fading out to the sides, jewel in the middle
void  DrawMenuAmbience(float time);                             // light + embers + dark corners in one call

#endif
