#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "text.h"
#include "font_data.h"
#include "shapes.h"

// ---------------------------------------------------------------- font pictures
struct LoadedFont {
	const FontData *data;
	const char     *path;
	unsigned int    tex;
	bool            tried;
};

static LoadedFont display = { &FONT_DISPLAY, "assets/fonts/display.tga", 0, false };
static LoadedFont body    = { &FONT_BODY,    "assets/fonts/body.tga",    0, false };

// Reads an uncompressed 32-bit .tga (white letters, alpha = coverage) into a mip-mapped texture
static unsigned int LoadFontTexture(const char *path, int w, int h) {
	FILE *f = fopen(path, "rb");
	if (!f) return 0;
	unsigned char hd[18];
	if (fread(hd, 1, 18, f) != 18 || hd[2] != 2 || hd[16] != 32 ||
	    (hd[12] | (hd[13] << 8)) != w || (hd[14] | (hd[15] << 8)) != h) { fclose(f);  return 0; }
	fseek(f, hd[0], SEEK_CUR);
	size_t bytes = (size_t)w * h * 4;
	unsigned char *raw = (unsigned char *)malloc(bytes), *rgba = (unsigned char *)malloc(bytes);
	if (!raw || !rgba || fread(raw, 1, bytes, f) != bytes) { free(raw);  free(rgba);  fclose(f);  return 0; }
	fclose(f);
	bool topDown = (hd[17] & 0x20) != 0;
	for (int row = 0; row < h; row++) {                 // rows in picture order: the top row first
		int src = topDown ? row : (h - 1 - row);
		for (int x = 0; x < w; x++) {
			const unsigned char *p = raw + ((size_t)src * w + x) * 4;
			unsigned char *q = rgba + ((size_t)row * w + x) * 4;
			q[0] = p[2];  q[1] = p[1];  q[2] = p[0];  q[3] = p[3];
		}
	}
	GLuint id = 0;
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_2D, id);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
	free(raw);  free(rgba);
	return id;
}

static LoadedFont &Pick(bool useDisplay) {
	LoadedFont &f = useDisplay ? display : body;
	if (!f.tried) { f.tried = true;  f.tex = LoadFontTexture(f.path, f.data->atlasW, f.data->atlasH); }
	return f;
}

// ---------------------------------------------------------------- drawing letters
static const GlyphInfo &GlyphOf(const FontData &d, unsigned char c) {
	if (c < FONT_FIRST || c >= FONT_FIRST + FONT_COUNT) c = '?';
	return d.g[c - FONT_FIRST];
}

static float RunWidth(const FontData &d, const char *s, float scale, float tracking) {
	float w = 0;
	int n = 0;
	for (; *s; s++, n++) w += GlyphOf(d, (unsigned char)*s).adv * scale + tracking;
	return n ? w - tracking : 0;                          // no spacing after the last letter
}

// One run of letters. Colours go from `top` (upper edge of the letters) to `bot` (lower edge).
static void DrawRun(const LoadedFont &f, float x, float y, const char *s, float size, float tracking,
                    const float *top, const float *bot) {
	const FontData &d = *f.data;
	float scale = size / d.size;
	GLboolean wasBlend = glIsEnabled(GL_BLEND);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, f.tex);
	glBegin(GL_QUADS);
	for (; *s; s++) {
		const GlyphInfo &g = GlyphOf(d, (unsigned char)*s);
		if (g.w > 8) {                                    // skip blank letters (space)
			float x0 = x + g.xoff * scale, x1 = x0 + g.w * scale;
			float y1 = y + g.yoff * scale, y0 = y1 - g.h * scale;
			float u0 = (float)g.x / d.atlasW, u1 = (float)(g.x + g.w) / d.atlasW;
			float v0 = (float)g.y / d.atlasH, v1 = (float)(g.y + g.h) / d.atlasH;     // v0 = top of the letter
			glColor4f(bot[0], bot[1], bot[2], bot[3]);
			glTexCoord2f(u0, v1);  glVertex2f(x0, y0);
			glTexCoord2f(u1, v1);  glVertex2f(x1, y0);
			glColor4f(top[0], top[1], top[2], top[3]);
			glTexCoord2f(u1, v0);  glVertex2f(x1, y1);
			glTexCoord2f(u0, v0);  glVertex2f(x0, y1);
		}
		x += g.adv * scale + tracking;
	}
	glEnd();
	glDisable(GL_TEXTURE_2D);
	if (!wasBlend) glDisable(GL_BLEND);
}

// Old bitmap-font fallback (only if the font pictures are missing)
static void *OldFont(void *font) { return font ? font : GLUT_BITMAP_HELVETICA_18; }

// ---------------------------------------------------------------- styled calls
void DrawTextSized(float x, float y, const char *str, float size, bool useDisplay, float tracking) {
	LoadedFont &f = Pick(useDisplay);
	GLfloat c[4];
	glGetFloatv(GL_CURRENT_COLOR, c);
	if (!f.tex) {                                         // fallback
		glRasterPos2f(x, y);
		for (const char *p = str; *p; p++) glutBitmapCharacter(OldFont(0), *p);
		return;
	}
	float sh[4] = { 0.0f, 0.0f, 0.0f, 0.55f * c[3] };    // soft shadow keeps text readable on any background
	float off = size * 0.055f;
	DrawRun(f, x + off, y - off, str, size, tracking, sh, sh);
	DrawRun(f, x, y, str, size, tracking, c, c);
	glColor4f(c[0], c[1], c[2], c[3]);
}

float TextWidthSized(const char *str, float size, bool useDisplay, float tracking) {
	const FontData &d = useDisplay ? FONT_DISPLAY : FONT_BODY;
	return RunWidth(d, str, size / d.size, tracking);
}

void DrawTextSizedCentered(float cx, float y, const char *str, float size, bool useDisplay, float tracking) {
	DrawTextSized(cx - TextWidthSized(str, size, useDisplay, tracking) / 2.0f, y, str, size, useDisplay, tracking);
}

void DrawTextSizedMiddle(float cx, float cy, const char *str, float size, bool useDisplay, float tracking) {
	const FontData &d = useDisplay ? FONT_DISPLAY : FONT_BODY;
	float cap = d.capHeight * size / d.size;
	DrawTextSizedCentered(cx, cy - cap / 2.0f, str, size, useDisplay, tracking);
}

// ---------------------------------------------------------------- the simple calls
// Old font argument -> style
struct Style { float size;  bool display;  float tracking; };
static Style StyleOf(void *font) {
	if (font == GLUT_BITMAP_TIMES_ROMAN_24) { Style s = { 30.0f, true, 2.0f };  return s; }    // titles
	if (font == GLUT_BITMAP_HELVETICA_12)   { Style s = { 17.0f, false, 0.0f }; return s; }    // small
	Style s = { 22.0f, false, 0.0f };                                                           // normal
	return s;
}

void DrawText(float x, float y, const char *str, void *font) {
	Style s = StyleOf(font);
	DrawTextSized(x, y, str, s.size, s.display, s.tracking);
}

float TextWidth(const char *str, void *font) {
	Style s = StyleOf(font);
	return TextWidthSized(str, s.size, s.display, s.tracking);
}

void DrawTextCentered(float cx, float y, const char *str, void *font) {
	DrawText(cx - TextWidth(str, font) / 2.0f, y, str, font);
}

void DrawTextMiddle(float cx, float cy, const char *str, void *font) {
	Style s = StyleOf(font);
	DrawTextSizedMiddle(cx, cy, str, s.size, s.display, s.tracking);
}

// ---------------------------------------------------------------- glowing title
void DrawTitleGlow(float cx, float y, const char *str, float size, float tracking, float time) {
	LoadedFont &f = Pick(true);
	if (!f.tex) { glColor3f(0.95f, 0.65f, 0.15f);  DrawTextSizedCentered(cx, y, str, size, true, tracking);  return; }
	float w = TextWidthSized(str, size, true, tracking);
	float x = cx - w / 2.0f;
	float flick = 0.80f + 0.12f * sinf(time * 5.1f) + 0.08f * sinf(time * 12.3f + 1.0f);   // a living flame

	// halo: a soft warm light behind the letters
	DrawGlow(cx, y + size * 0.30f, w * 0.60f, size * 1.05f, 1.0f, 0.50f, 0.10f, 0.20f * flick);

	float sh[4]  = { 0.0f, 0.0f, 0.0f, 0.65f };
	DrawRun(f, x + size * 0.04f, y - size * 0.06f, str, size, tracking, sh, sh);
	float top[4] = { 1.00f, 0.95f, 0.78f, 1.0f };         // pale flame at the top...
	float bot[4] = { 1.00f, 0.62f, 0.16f, 1.0f };         // ...amber at the bottom
	DrawRun(f, x, y, str, size, tracking, top, bot);
}
