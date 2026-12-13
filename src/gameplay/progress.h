#ifndef PROGRESS_H
#define PROGRESS_H

// Which levels are unlocked / finished, stars and best survival time.
// Saved in progress.dat next to the exe.
void ProgressLoad();
void ProgressComplete(int level, int stars);   // marks done, keeps the best stars, unlocks the next level
void ProgressUnlockAll();                      // testing helper (U in the level select)
bool ProgressIsUnlocked(int level);
bool ProgressIsDone(int level);
int  ProgressStars(int level);                 // 0..3 earned on a level
int  ProgressStarsFor(float oilLeft);          // rating for finishing with this much oil (0..1)
int  ProgressHighestUnlocked();
int  ProgressBestSurvival();                   // best survival time in seconds
void ProgressSetBestSurvival(int seconds);

#endif
