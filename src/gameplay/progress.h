#ifndef PROGRESS_H
#define PROGRESS_H

// Which levels are unlocked / finished. Saved in progress.dat next to the exe.
void ProgressLoad();
void ProgressComplete(int level);     // marks done + unlocks the next level
void ProgressUnlockAll();             // testing helper (U in the level select)
bool ProgressIsUnlocked(int level);
bool ProgressIsDone(int level);
int  ProgressHighestUnlocked();
int  ProgressBestSurvival();               // best survival time in seconds
void ProgressSetBestSurvival(int seconds);

#endif
