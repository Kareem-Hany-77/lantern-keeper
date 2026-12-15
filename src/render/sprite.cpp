#include <windows.h>
#include <gl/gl.h>
#include "sprite.h"
#include "shapes.h"

// Colour of one pixel character. Returns false for transparent pixels.
static bool Palette(char c, float &r, float &g, float &b) {
	switch (c) {
	// player (see sprite_player.cpp)
	case 'X': r = 0.09f; g = 0.05f; b = 0.13f; return true;
	case 'h': r = 0.41f; g = 0.24f; b = 0.13f; return true;
	case 'H': r = 0.27f; g = 0.16f; b = 0.09f; return true;
	case 'j': r = 0.69f; g = 0.45f; b = 0.25f; return true;
	case 's': r = 0.94f; g = 0.75f; b = 0.59f; return true;
	case 'S': r = 0.78f; g = 0.55f; b = 0.44f; return true;
	case 'L': r = 1.00f; g = 0.87f; b = 0.67f; return true;
	case 'e': r = 0.11f; g = 0.07f; b = 0.12f; return true;
	case 'W': r = 0.98f; g = 0.96f; b = 0.94f; return true;
	case 'p': r = 0.52f; g = 0.34f; b = 0.80f; return true;
	case 'P': r = 0.35f; g = 0.23f; b = 0.60f; return true;
	case 'u': r = 0.77f; g = 0.56f; b = 0.89f; return true;
	case 'r': r = 0.91f; g = 0.47f; b = 0.16f; return true;
	case 'R': r = 0.66f; g = 0.31f; b = 0.12f; return true;
	case 'g': r = 1.00f; g = 0.69f; b = 0.33f; return true;
	case 'l': r = 0.48f; g = 0.31f; b = 0.16f; return true;
	case 't': r = 0.69f; g = 0.47f; b = 0.27f; return true;
	case 'a': r = 0.33f; g = 0.21f; b = 0.12f; return true;
	case 'y': r = 1.00f; g = 0.87f; b = 0.33f; return true;
	case 'n': r = 0.31f; g = 0.23f; b = 0.47f; return true;
	case 'N': r = 0.20f; g = 0.15f; b = 0.34f; return true;
	case 'b': r = 0.29f; g = 0.19f; b = 0.14f; return true;
	case 'B': r = 0.18f; g = 0.12f; b = 0.10f; return true;
	case 'c': r = 0.49f; g = 0.35f; b = 0.22f; return true;
	case 'm': r = 0.51f; g = 0.51f; b = 0.56f; return true;
	case 'M': r = 0.27f; g = 0.27f; b = 0.33f; return true;
	case 'f': r = 1.00f; g = 0.81f; b = 0.25f; return true;
	case 'F': r = 1.00f; g = 0.49f; b = 0.09f; return true;
	case 'w': r = 1.00f; g = 0.98f; b = 0.82f; return true;
	// enemies + oil drop
	case 'k': r = 0.09f; g = 0.03f; b = 0.14f; return true;
	case 'o': r = 1.00f; g = 0.55f; b = 0.10f; return true;
	case 'O': r = 1.00f; g = 0.88f; b = 0.55f; return true;
	case 'd': r = 0.80f; g = 0.38f; b = 0.05f; return true;
	case 'G': r = 0.80f; g = 0.90f; b = 0.97f; return true;   // ghost body
	case 'Q': r = 0.52f; g = 0.64f; b = 0.82f; return true;   // ghost shade
	case 'v': r = 0.17f; g = 0.08f; b = 0.26f; return true;
	// boss volumetric shading
	case 'z': r = 0.04f; g = 0.02f; b = 0.07f; return true;   // deepest core shadow
	case 'D': r = 0.26f; g = 0.16f; b = 0.45f; return true;   // cloak shadow midtone
	case 'I': r = 0.78f; g = 0.82f; b = 0.92f; return true;   // bright armor/horn rim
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
