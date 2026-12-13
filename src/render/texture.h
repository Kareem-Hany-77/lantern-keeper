#ifndef TEXTURE_H
#define TEXTURE_H

// Loads an uncompressed 24/32-bit .tga picture (sides must be powers of two, e.g. 128 or 1024)
// into an OpenGL texture. Returns the texture id, or 0 if the file is missing/unreadable,
// so callers can fall back to drawing with plain shapes.
unsigned int TextureLoad(const char *path, bool repeat);

void TextureOn(unsigned int id);    // start drawing textured quads (glColor tints the picture)
void TextureOff();

#endif
