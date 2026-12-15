#ifndef PLATFORM_H
#define PLATFORM_H

struct Platform {
	float x, y, w, h;   // bottom-left corner + size
};

const int MAX_PLATFORMS = 128;
extern Platform gPlatforms[MAX_PLATFORMS];
extern int      gPlatformCount;

void PlatformsClear();
void PlatformAdd(float x, float y, float w, float h);
void PlatformsDraw();
void PlatformsPreload();     // loads the rock texture now (the loading screen calls this)

#endif
