#include "button_list.h"

void ListInit(ButtonList &l, const char *const *labels, int count,
              float cx, float y, float w, float h, float gap, bool horizontal) {
	if (count > LIST_MAX) count = LIST_MAX;
	l.count = count;  l.sel = 0;
	float total = count * w + (count - 1) * gap;
	for (int i = 0; i < count; i++) {
		Button &b = l.b[i];
		b.label = labels[i];  b.w = w;  b.h = h;
		if (horizontal) { b.x = cx - total / 2 + i * (w + gap);  b.y = y; }
		else            { b.x = cx - w / 2;                      b.y = y - i * (h + gap); }
	}
}

void ListDraw(const ButtonList &l) {
	for (int i = 0; i < l.count; i++) DrawButton(l.b[i], i == l.sel);
}

void ListStep(ButtonList &l, int dir) {
	if (l.count > 0) l.sel = (l.sel + dir + l.count) % l.count;
}

void ListHover(ButtonList &l, float x, float y) {
	for (int i = 0; i < l.count; i++) if (PointInButton(l.b[i], x, y)) l.sel = i;
}

int ListClick(const ButtonList &l, float x, float y) {
	for (int i = 0; i < l.count; i++) if (PointInButton(l.b[i], x, y)) return i;
	return -1;
}
