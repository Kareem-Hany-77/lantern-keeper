#ifndef TEXT_H
#define TEXT_H

// Draws text with its left-baseline at (x, y) in world coordinates
void DrawText(float x, float y, const char *str, void *font = 0);
// Width of a string in world units (pixels / current scale)
float TextWidth(const char *str, void *font = 0);
// Draws text centered horizontally on cx
void DrawTextCentered(float cx, float y, const char *str, void *font = 0);

// Draws text centred on (cx, cy) horizontally and vertically
void DrawTextMiddle(float cx, float cy, const char *str, void *font = 0);

#endif
