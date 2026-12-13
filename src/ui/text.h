#ifndef TEXT_H
#define TEXT_H

// Draws text with its left-baseline at (x, y) in world coordinates
void DrawText(float x, float y, const char *str, void *font = 0);
// Width of a string in pixels
int TextWidth(const char *str, void *font = 0);
// Draws text centered horizontally on cx
void DrawTextCentered(float cx, float y, const char *str, void *font = 0);

#endif
