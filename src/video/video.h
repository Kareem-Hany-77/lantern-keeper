#ifndef VIDEO_H
#define VIDEO_H

// Full-screen story videos: the intro (when level 1 starts) and the outro (after level 10).
// Put the files in assets/video/ named  intro.mp4  and  outro.mp4  (.wmv / .avi / .mpg also work).
// The video brings its own sound, so the game music is switched off while it plays.
// SPACE, ENTER, ESC or a mouse click skips it.
enum VideoId { VIDEO_INTRO, VIDEO_OUTRO };

// Starts the video. Returns true if it is playing now: the game then shows STATE_VIDEO and
// onDone() is called once when the video ends or is skipped.
// Returns false (and calls nothing) if the file is missing or cannot be played, so the
// caller just carries on with the game.
bool VideoPlay(VideoId id, void (*onDone)());

void VideoUpdate();      // once per game frame while STATE_VIDEO
void VideoDraw();        // black screen + the skip hint under the picture

#endif
