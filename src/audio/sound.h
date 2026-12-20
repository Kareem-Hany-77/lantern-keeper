#ifndef SOUND_H
#define SOUND_H

// Every sound in the game. The files live in assets/sounds/.
enum SoundId {
	SFX_JUMP = 0,
	SFX_OIL_PICKUP,
	SFX_ENEMY_HIT,
	SFX_LANTERN_OUT,
	SFX_LEVEL_WIN,
	SFX_CLICK,
	SFX_COUNT
};

enum MusicTrack {
	MUSIC_NONE = -1,
	MUSIC_THEME = 0,       // menu and levels: the slow pulse
	MUSIC_SURVIVAL,        // survival: the same piece, faster
	MUSIC_COUNT
};

// How the music sits under what is happening on screen.
enum MusicMood {
	MOOD_NORMAL = 0,       // playing
	MOOD_SINKING,          // the results panel on a loss: quieter and darker
	MOOD_LIFTED            // the results panel on a win: open and bright
};

void SoundInit();                   // call once at startup; silent if a file is missing
void SoundPlay(SoundId id);         // one-shot effect
void SoundMusic(MusicTrack track);  // switch the looping track (same track = no restart)
void SoundMusicMood(MusicMood mood); // eased over about half a second
// The music slows down and sinks underwater (the lantern is dying). false brings it back.
void SoundMusicUnderwater(bool on);
void SoundSetMusicGain(float gain);  // 0..1, ready for a volume menu
void SoundSetSfxGain(float gain);

#endif
