#ifndef LOADING_H
#define LOADING_H

// The loading screen shown when the game starts: a picture (assets/loading.jpg) with a yellow
// bar under it. Each step is run on its own frame so the bar moves with the real work.
typedef void (*LoadStep)();

void LoadingStart(const LoadStep *steps, int count, void (*onDone)());
void LoadingUpdate();     // every frame: runs the next step, moves the bar, then fades out
void LoadingDraw();

#endif
