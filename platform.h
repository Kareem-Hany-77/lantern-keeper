#ifndef PLATFORM_H
#define PLATFORM_H

struct Platform {
	float x, y, w, h;   // bottom-left corner + size
};

const int MAX_PLATFORMS = 32;
extern Platform gPlatforms[MAX_PLATFORMS];
extern int      gPlatformCount;

void PlatformsClear();
void PlatformAdd(float x, float y, float w, float h);
void PlatformsDraw();
void PlatformsLoadTest();   // temporary test layout (levels replace this later)

#endif
