#ifndef BACKGROUND_H
#define BACKGROUND_H

// The cave picture behind everything (falls back to stone tiles + stalactites)
void BackgroundDraw();
void BackgroundDrawFill(int w, int h);   // the cave, dimmed, over a whole w x h window (fills the side bars)
void BackgroundPreload();    // loads the picture now (the loading screen calls this)

#endif
