#ifndef SHAPES_H
#define SHAPES_H

// Filled rectangle, (x, y) = bottom-left corner. Uses the current glColor.
void DrawRect(float x, float y, float w, float h);

// Same, with a colour + transparency
void DrawRectA(float x, float y, float w, float h, float r, float g, float b, float a);
// Five-pointed star centred on (cx, cy); uses the current glColor
void DrawStar(float cx, float cy, float r);
// Soft light: an oval that is brightest in the middle and fades to nothing, ADDED onto the picture
void DrawGlow(float cx, float cy, float rx, float ry, float r, float g, float b, float a);
// Rectangle with the four corners cut off. top / bot = colours {r, g, b, a} of the upper / lower edge.
void DrawChamfered(float x, float y, float w, float h, float cut, const float *top, const float *bot);
void DrawChamferedOutline(float x, float y, float w, float h, float cut, float r, float g, float b, float a, float width);
void DrawDiamond(float cx, float cy, float r);          // small filled diamond, current colour
// Dark carved panel with a gold frame (pause / result / settings screens)
void DrawPanel(float x, float y, float w, float h);

#endif
