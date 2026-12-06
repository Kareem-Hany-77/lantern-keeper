#ifndef LIGHT_H
#define LIGHT_H

// Darkens the whole screen except a soft circle of light at (cx, cy) with radius r,
// then adds a warm glow inside the circle. Call after drawing the world.
void LightDraw(float cx, float cy, float r);

#endif
