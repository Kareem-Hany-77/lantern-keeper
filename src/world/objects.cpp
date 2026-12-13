#include <windows.h>
#include <gl/gl.h>
#include <math.h>
#include "objects.h"
#include "sprite.h"

struct OilDrop {
	float x, y;
	float phase;
	bool  active;
};

static OilDrop drops[MAX_OIL_DROPS];
static int     dropCount = 0;

void ObjectsClear() { dropCount = 0; }

void ObjectAddOil(float x, float y) {
	int slot = -1;
	for (int i = 0; i < dropCount; i++) if (!drops[i].active) { slot = i; break; }   // reuse collected slots
	if (slot < 0) { if (dropCount >= MAX_OIL_DROPS) return; slot = dropCount++; }
	OilDrop &d = drops[slot];
	d.x = x;  d.y = y;
	d.phase = slot * 1.3f;
	d.active = true;
}

int ObjectsOilCount() {
	int n = 0;
	for (int i = 0; i < dropCount; i++) if (drops[i].active) n++;
	return n;
}

void ObjectsUpdate() {
	for (int i = 0; i < dropCount; i++) drops[i].phase += 0.08f;
}

int ObjectsCollectOil(const Player &p) {
	int n = 0;
	for (int i = 0; i < dropCount; i++) {
		OilDrop &d = drops[i];
		if (!d.active) continue;
		float cy = d.y + sinf(d.phase) * 3.0f;
		bool hit = p.x < d.x + 8 && p.x + p.w > d.x - 8 &&
		           p.y < cy + 10 && p.y + p.h > cy - 9;
		if (hit) { d.active = false; n++; }
	}
	return n;
}

static void DrawDrop(float x, float y) {
	DrawSprite(SPR_OIL_DROP, x - 7, y - 9, 2.0f);       // 14 x 22 px, centred on (x, y)
}

void ObjectsDraw(float lx, float ly, float lr, bool hideInDark) {
	float seeR = lr * 0.8f;
	if (seeR < 60.0f) seeR = 60.0f;                         // never impossible, even with a tiny light
	for (int i = 0; i < dropCount; i++) {
		if (!drops[i].active) continue;
		float y = drops[i].y + sinf(drops[i].phase) * 3.0f;
		float dx = drops[i].x - lx, dy = y - ly;
		if (hideInDark && dx * dx + dy * dy > seeR * seeR) continue;
		DrawDrop(drops[i].x, y);
	}
}
