#ifndef UI_H
#define UI_H

struct Button {
	float x, y, w, h;      // bottom-left corner + size
	const char *label;
};

void DrawButton(const Button &b, bool selected);
bool PointInButton(const Button &b, float px, float py);

#endif
