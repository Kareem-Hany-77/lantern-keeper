#include <windows.h>
#include <olectl.h>
#include <gl/gl.h>
#include <stdio.h>
#include "texture.h"

#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "uuid.lib")

// Reads the whole file into a movable global block (what CreateStreamOnHGlobal wants)
static HGLOBAL ReadFile(const char *path) {
	FILE *f = fopen(path, "rb");
	if (!f) return 0;
	fseek(f, 0, SEEK_END);
	long size = ftell(f);
	fseek(f, 0, SEEK_SET);
	if (size <= 0) { fclose(f);  return 0; }
	HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)size);
	void *p = mem ? GlobalLock(mem) : 0;
	if (!p || fread(p, 1, (size_t)size, f) != (size_t)size) {
		if (p) GlobalUnlock(mem);
		if (mem) GlobalFree(mem);
		fclose(f);
		return 0;
	}
	GlobalUnlock(mem);
	fclose(f);
	return mem;
}

unsigned int TexturePictureLoad(const char *path, int texW, int texH, float *aspect) {
	HGLOBAL mem = ReadFile(path);
	if (!mem) return 0;
	CoInitializeEx(0, COINIT_APARTMENTTHREADED);        // harmless if COM is already up
	IStream *stream = 0;
	if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &stream))) { GlobalFree(mem);  return 0; }
	IPicture *pic = 0;
	HRESULT hr = OleLoadPicture(stream, 0, FALSE, IID_IPicture, (void **)&pic);
	stream->Release();                                  // also frees mem
	if (FAILED(hr) || !pic) return 0;

	OLE_XSIZE_HIMETRIC hmW = 0;  OLE_YSIZE_HIMETRIC hmH = 0;
	pic->get_Width(&hmW);  pic->get_Height(&hmH);
	if (aspect && hmH > 0) *aspect = (float)hmW / (float)hmH;

	BITMAPINFO bi = {};
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = texW;
	bi.bmiHeader.biHeight = -texH;                      // top-down rows
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	void *bits = 0;
	HDC dc = CreateCompatibleDC(0);
	HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, 0, 0);
	if (!dc || !dib || !bits) {
		if (dib) DeleteObject(dib);
		if (dc) DeleteDC(dc);
		pic->Release();
		return 0;
	}
	HGDIOBJ old = SelectObject(dc, dib);
	SetStretchBltMode(dc, HALFTONE);
	SetBrushOrgEx(dc, 0, 0, 0);
	pic->Render(dc, 0, 0, texW, texH, 0, hmH, hmW, -hmH, 0);   // negative height = right way up
	GdiFlush();

	unsigned char *rgb = (unsigned char *)malloc((size_t)texW * texH * 3);
	GLuint id = 0;
	if (rgb) {
		const unsigned char *src = (const unsigned char *)bits;
		for (int row = 0; row < texH; row++) {          // BGRA top-down -> RGB bottom-up
			const unsigned char *s = src + (size_t)(texH - 1 - row) * texW * 4;
			unsigned char *d = rgb + (size_t)row * texW * 3;
			for (int x = 0; x < texW; x++) {
				d[x * 3 + 0] = s[x * 4 + 2];
				d[x * 3 + 1] = s[x * 4 + 1];
				d[x * 3 + 2] = s[x * 4 + 0];
			}
		}
		glGenTextures(1, &id);
		glBindTexture(GL_TEXTURE_2D, id);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texW, texH, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb);
		free(rgb);
	}
	SelectObject(dc, old);
	DeleteObject(dib);
	DeleteDC(dc);
	pic->Release();
	return id;
}
