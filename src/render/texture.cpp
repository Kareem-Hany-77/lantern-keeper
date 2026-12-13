#include <windows.h>
#include <gl/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include "texture.h"

unsigned int TextureLoad(const char *path, bool repeat) {
	FILE *f = fopen(path, "rb");
	if (!f) return 0;
	unsigned char h[18];
	if (fread(h, 1, 18, f) != 18) { fclose(f); return 0; }
	int w = h[12] | (h[13] << 8), ht = h[14] | (h[15] << 8), bpp = h[16];
	bool topDown = (h[17] & 0x20) != 0;
	if (h[2] != 2 || (bpp != 24 && bpp != 32) || w <= 0 || ht <= 0) { fclose(f); return 0; }
	fseek(f, h[0], SEEK_CUR);                                   // skip the optional id field

	int bytes = bpp / 8;
	unsigned char *raw = (unsigned char *)malloc((size_t)w * ht * bytes);
	unsigned char *rgb = (unsigned char *)malloc((size_t)w * ht * 3);
	if (!raw || !rgb || fread(raw, 1, (size_t)w * ht * bytes, f) != (size_t)w * ht * bytes) {
		free(raw);  free(rgb);  fclose(f);  return 0;
	}
	fclose(f);
	for (int row = 0; row < ht; row++) {                         // BGR(A) -> RGB, bottom row first
		int src = topDown ? (ht - 1 - row) : row;
		for (int x = 0; x < w; x++) {
			const unsigned char *p = raw + ((size_t)src * w + x) * bytes;
			unsigned char *q = rgb + ((size_t)row * w + x) * 3;
			q[0] = p[2];  q[1] = p[1];  q[2] = p[0];
		}
	}
	GLuint id = 0;
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_2D, id);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, ht, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb);
	free(raw);  free(rgb);
	return id;
}

void TextureOn(unsigned int id) { glEnable(GL_TEXTURE_2D);  glBindTexture(GL_TEXTURE_2D, id); }
void TextureOff()               { glDisable(GL_TEXTURE_2D); }
