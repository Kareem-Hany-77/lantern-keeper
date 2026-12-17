#ifndef FONT_DATA_H
#define FONT_DATA_H

// Where every letter sits inside a baked font picture (see tools/make_font_atlas.py).
// Letters are the printable ASCII range, space (32) to ~ (126).
const int FONT_FIRST = 32;
const int FONT_COUNT = 95;

struct GlyphInfo {
	short x, y, w, h;      // the letter's box in the picture, in picture pixels (top-left origin)
	short xoff, yoff;      // box left edge relative to the pen / box top edge ABOVE the baseline
	float adv;             // how far the pen moves after the letter
};

struct FontData {
	int   atlasW, atlasH;  // picture size in pixels
	float size;            // the size the letters were drawn at (em, in picture pixels)
	float capHeight;       // height of a capital letter at that size
	float lineHeight;
	GlyphInfo g[FONT_COUNT];
};

extern const FontData FONT_DISPLAY;   // Cinzel Bold: titles and buttons
extern const FontData FONT_BODY;      // Alegreya Sans Medium: small text

#endif
