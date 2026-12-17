#ifndef TEXT_H
#define TEXT_H

// Text is drawn from baked font pictures (assets/fonts/*.tga, see tools/make_font_atlas.py):
// Cinzel for titles and buttons, Alegreya Sans for small text. The letters are quads in world
// units, so they scale with the window like everything else. If the pictures are missing the
// old GLUT bitmap fonts are used instead.

// ---- the simple calls (same as before): the `font` argument picks a size and style ----
//   0 / GLUT_BITMAP_HELVETICA_18  -> normal text      GLUT_BITMAP_HELVETICA_12 -> small text
//   GLUT_BITMAP_TIMES_ROMAN_24    -> big title letters
void  DrawText(float x, float y, const char *str, void *font = 0);          // left end on the baseline at (x, y)
float TextWidth(const char *str, void *font = 0);                           // in world units
void  DrawTextCentered(float cx, float y, const char *str, void *font = 0);
void  DrawTextMiddle(float cx, float cy, const char *str, void *font = 0);  // centred both ways

// ---- full control. size = height of the letter box in world units (roughly the line height),
// display = true for the title font, tracking = extra space between letters ----
void  DrawTextSized(float x, float y, const char *str, float size, bool display, float tracking = 0);
float TextWidthSized(const char *str, float size, bool display, float tracking = 0);
void  DrawTextSizedCentered(float cx, float y, const char *str, float size, bool display, float tracking = 0);
void  DrawTextSizedMiddle(float cx, float cy, const char *str, float size, bool display, float tracking = 0);

// Big glowing title: warm gradient letters on a flickering halo. `time` = seconds (any increasing number).
void  DrawTitleGlow(float cx, float y, const char *str, float size, float tracking, float time);

#endif
