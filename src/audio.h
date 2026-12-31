/* Audio function declarations. */
#ifndef AUDIO_H
#define AUDIO_H
#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"

/*
 * AI-assisted: Defined AudioState struct and audio module function declarations.
 * Purpose: Manage all game SFX (Sound) and looping BGM (Music) without global variables.
 * Verification: Pending compilation together with Raylib and teammate's main loop.
 */
typedef struct {
    Sound eat;
    Sound booster;
    Sound crash;
    Sound level_clear;
    Sound win;
    Music music;
    int loaded;    /* 1 if audio device and assets are ready, 0 otherwise */
} AudioState;

void audio_init(AudioState *a);
void audio_update(AudioState *a);
void audio_play_eat(const AudioState *a);
void audio_play_booster(const AudioState *a);
void audio_play_crash(const AudioState *a);
void audio_play_level_clear(const AudioState *a);
void audio_play_win(const AudioState *a);
void audio_close(AudioState *a);

#endif /* AUDIO_H */
#endif