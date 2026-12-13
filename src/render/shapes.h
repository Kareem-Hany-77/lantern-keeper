#ifndef SHAPES_H
#define SHAPES_H

// Filled rectangle, (x, y) = bottom-left corner. Uses the current glColor.
void DrawRect(float x, float y, float w, float h);

// Same, with a colour + transparency
void DrawRectA(float x, float y, float w, float h, float r, float g, float b, float a);
// Five-pointed star centred on (cx, cy); uses the current glColor
void DrawStar(float cx, float cy, float r);
// Dark translucent panel with an orange top edge (pause / result screens)
void DrawPanel(float x, float y, float w, float h);

#endif
