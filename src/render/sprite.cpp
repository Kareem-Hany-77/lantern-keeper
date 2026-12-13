#include <windows.h>
#include <gl/gl.h>
#include "sprite.h"
#include "shapes.h"

// Colour of one pixel character. Returns false for transparent pixels.
static bool Palette(char c, float &r, float &g, float &b) {
	switch (c) {
	case 'h': r = 0.42f; g = 0.26f; b = 0.14f; return true;
	case 's': r = 0.95f; g = 0.78f; b = 0.62f; return true;
	case 'e': r = 0.12f; g = 0.08f; b = 0.10f; return true;
	case 'p': r = 0.58f; g = 0.36f; b = 0.82f; return true;
	case 'q': r = 0.40f; g = 0.24f; b = 0.60f; return true;
	case 'b': r = 0.20f; g = 0.14f; b = 0.18f; return true;
	case 'y': r = 1.00f; g = 0.85f; b = 0.15f; return true;
	case 'w': r = 1.00f; g = 0.98f; b = 0.70f; return true;
	case 'm': r = 0.50f; g = 0.50f; b = 0.56f; return true;
	case 'n': r = 0.30f; g = 0.22f; b = 0.40f; return true;   // trousers
	case 'k': r = 0.09f; g = 0.03f; b = 0.14f; return true;
	case 'o': r = 1.00f; g = 0.55f; b = 0.10f; return true;
	case 'O': r = 1.00f; g = 0.88f; b = 0.55f; return true;
	case 'd': r = 0.80f; g = 0.38f; b = 0.05f; return true;
	case 'v': r = 0.17f; g = 0.08f; b = 0.26f; return true;
	}
	return false;
}

void DrawSprite(const Sprite &s, float x, float y, float scale, bool flipX, bool frozen) {
	for (int row = 0; row < s.h; row++) {
		float py = y + (s.h - 1 - row) * scale;               // row 0 is the top
		int c = 0;
		while (c < s.w) {                                     // join equal pixels into one quad
			char ch = s.rows[row][c];
			int e = c;
			while (e < s.w && s.rows[row][e] == ch) e++;
			float r, g, b;
			if (Palette(ch, r, g, b)) {
				if (frozen) {                                 // stone-grey tint while frozen
					float lum = 0.3f * r + 0.59f * g + 0.11f * b;
					r = 0.28f + lum;  g = 0.31f + lum;  b = 0.44f + lum;
				}
				glColor3f(r, g, b);
				float x0 = flipX ? x + (s.w - e) * scale : x + c * scale;
				DrawRect(x0, py, (e - c) * scale, scale);
			}
			c = e;
		}
	}
}
