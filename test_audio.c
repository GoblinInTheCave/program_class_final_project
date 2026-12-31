/*
 * AI-assisted: Created standalone test_audio.c to verify AudioState and all 6 audio files.
 * Purpose: Open a minimal Raylib window, loop BGM via audio_update(), and trigger each SFX
 *          with keys 1-5 to check loading and relative volume.
 * Verification: Pending compilation and manual listening test on Windows with Raylib.
 */
#include "raylib.h"
#include "audio.h"

int main(void)
{
    InitWindow(480, 260, "Audio Test");
    SetTargetFPS(60);

    AudioState audio;
    audio_init(&audio);

    while (!WindowShouldClose()) {
        /* 每一幀都呼叫，背景音樂才會持續串流播放 */
        audio_update(&audio);

        if (IsKeyPressed(KEY_ONE))   audio_play_eat(&audio);
        if (IsKeyPressed(KEY_TWO))   audio_play_booster(&audio);
        if (IsKeyPressed(KEY_THREE)) audio_play_crash(&audio);
        if (IsKeyPressed(KEY_FOUR))  audio_play_level_clear(&audio);
        if (IsKeyPressed(KEY_FIVE))  audio_play_win(&audio);

        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("Music should be looping...", 20, 20, 20, RAYWHITE);
        DrawText("1: eat.ogg", 20, 70, 20, LIGHTGRAY);
        DrawText("2: booster.ogg", 20, 100, 20, LIGHTGRAY);
        DrawText("3: crash.ogg", 20, 130, 20, LIGHTGRAY);
        DrawText("4: level_clear.ogg", 20, 160, 20, LIGHTGRAY);
        DrawText("5: win.ogg", 20, 190, 20, LIGHTGRAY);
        DrawText("ESC or close window to quit", 20, 230, 16, YELLOW);
        EndDrawing();
    }

    audio_close(&audio);
    CloseWindow();
    return 0;
}