#ifndef MIXER_H
#define MIXER_H

// One stereo output stream for the whole game: the looping music plus a few
// one-shot effects, mixed in software and handed to waveOut. Everything is
// 44.1 kHz, 16-bit.
//
// Why not PlaySound + mciSendString? PlaySound plays one sound at a time and
// has no volume control, and MCI's waveaudio does not give a usable per-stream
// gain either. Mixing here keeps music and effects independent (each has its
// own gain), so the music can sink on a loss and open up on a win without
// touching the effects.

const int MIX_RATE       = 44100;
const int MIX_MAX_VOICES = 12;
const int MIX_TAG_MUSIC  = 0;      // tag 0 belongs to the music

void MixerInit();                  // opens the output device; harmless if it fails
void MixerShutdown();
bool MixerReady();                 // false when there is no usable device

// Starts a voice. gain is linear (1.0 = as recorded). Returns false when every
// voice is busy.
bool MixerPlay(const short *samples, int frames, int channels, bool loop, float gain, int tag);
void MixerStopTag(int tag);        // stops every voice carrying this tag

// Gain and tone of every voice carrying a tag. Both are eased towards the new
// value over about half a second, so a change never clicks and never sounds
// like a slider being yanked.
void MixerSetGain(int tag, float gain);
// muffle 0..1 darkens (a loss), open 0..1 brightens (a win). They share one
// one-pole filter per voice, so the cost is two multiplies a sample.
void MixerSetShape(int tag, float muffle, float open);

// "Underwater" 0..1 for every voice carrying a tag: the sound slows down (down to half speed, so
// the pitch sinks an octave), goes dull and wobbles a little. Eased over about 0.4 s, and back
// the same way when it returns to 0. Used on the music when the lantern dies.
void MixerSetWater(int tag, float amount);

// Renders the next "frames" of the mix (frames <= MIX_CHUNK). The output thread
// calls this; the offline test harness calls it directly.
const int MIX_CHUNK = 512;
void MixerMixFrames(short *out, int frames);

#endif
