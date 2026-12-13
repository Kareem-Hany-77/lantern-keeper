#ifndef UI_H
#define UI_H

struct Button {
	float x, y, w, h;      // bottom-left corner + size
	const char *label;
};

void DrawButton(const Button &b, bool selected);
bool PointInButton(const Button &b, float px, float py);

// A small keyboard-key icon with a label. (x, y) = bottom-left. Returns its width.
float DrawKeycap(float x, float y, const char *label, float alpha = 1.0f);

#endif
