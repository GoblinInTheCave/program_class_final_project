/* Sound effects and background music. */
#include "audio.h"

/*
 * AI-assisted: Implemented audio_init, audio_update, playback helpers, and audio_close.
 * Purpose: Safely initialize Raylib audio device, load 5 SFX + 1 looping BGM from assets/,
 *          stream music each frame, and release resources on exit without global variables.
 * Verification: Pending compilation with Raylib and manual audio playback check.
 */
void audio_init(AudioState *a)
{
    a->loaded = 0;
    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        return;
    }

    a->eat         = LoadSound("assets/eat.ogg");
    a->booster     = LoadSound("assets/booster.ogg");
    a->crash       = LoadSound("assets/crash.ogg");
    a->level_clear = LoadSound("assets/level_clear.ogg");
    a->win         = LoadSound("assets/win.ogg");
    a->music       = LoadMusicStream("assets/music.ogg");

    a->music.looping = true;
    /*
     * AI-assisted: Added relative volume balancing in audio_init.
     * Purpose: Lower BGM and louder SFX so crash and win stand out at 1.0f without clipping.
     * Verification: Pending recompilation and manual listening test via test_audio.exe.
     */
    SetMusicVolume(a->music, 0.2f);
    SetSoundVolume(a->eat, 0.6f);
    SetSoundVolume(a->booster, 0.65f);
    SetSoundVolume(a->level_clear, 0.7f);
    SetSoundVolume(a->crash, 1.0f);
    SetSoundVolume(a->win, 1.0f);

    PlayMusicStream(a->music);
    a->loaded = 1;
}

void audio_update(AudioState *a)
{
    if (a->loaded) {
        UpdateMusicStream(a->music);
    }
}

void audio_play_eat(const AudioState *a)
{
    if (a->loaded) {
        PlaySound(a->eat);
    }
}

void audio_play_booster(const AudioState *a)
{
    if (a->loaded) {
        PlaySound(a->booster);
    }
}

void audio_play_crash(const AudioState *a)
{
    if (a->loaded) {
        PlaySound(a->crash);
    }
}

void audio_play_level_clear(const AudioState *a)
{
    if (a->loaded) {
        PlaySound(a->level_clear);
    }
}

void audio_play_win(const AudioState *a)
{
    if (a->loaded) {
        PlaySound(a->win);
    }
}

void audio_close(AudioState *a)
{
    if (!a->loaded) {
        return;
    }

    StopMusicStream(a->music);
    UnloadMusicStream(a->music);
    UnloadSound(a->eat);
    UnloadSound(a->booster);
    UnloadSound(a->crash);
    UnloadSound(a->level_clear);
    UnloadSound(a->win);
    CloseAudioDevice();
    a->loaded = 0;
}