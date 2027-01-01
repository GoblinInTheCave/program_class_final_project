/* Program entry: window, keyboard input and main loop. */
/*
 * AI use in this file (tool: Claude, Anthropic)
 * - Written by Claude: the input functions and the main loop.
 * - Written by GoblinInTheCave from an example by Claude: play_sounds.
 * - Claude merged the sprite loading (coldwater0325) with the sound code.
 * Verification: compiled with -Wall -Wextra without warnings and played on Windows.
 */
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "game.h"
#include "render.h"
#include "config.h"
#include "audio.h"

/* Direction key pressed in this frame, or {0, 0}. */
static Point read_direction(void){
    if(IsKeyPressed(KEY_W)) return (Point){-1, 0};
    if(IsKeyPressed(KEY_S)) return (Point){1, 0};
    if(IsKeyPressed(KEY_A)) return (Point){0, -1};
    if(IsKeyPressed(KEY_D)) return (Point){0, 1};
    return (Point){0, 0};
}

/* Number key pressed in this frame, or -1. */
static int read_digit(void){
    for(int i=0;i<=9;i++){
        if(IsKeyPressed(KEY_ZERO + i) || IsKeyPressed(KEY_KP_0 + i)) return i;
    }
    return -1;
}

static GameInput read_input(void){
    GameInput in;
    in.dir = read_direction();
    in.digit = read_digit();
    in.enter = IsKeyPressed(KEY_ENTER);
    in.backspace = IsKeyPressed(KEY_BACKSPACE);
    in.tab = IsKeyPressed(KEY_TAB);
    in.pause = IsKeyPressed(KEY_P);
    in.yes = IsKeyPressed(KEY_Y);
    in.no = IsKeyPressed(KEY_N);
    return in;
}

/* Play one sound for everything that happened in this frame. */
static void play_sounds(const AudioState *a,const GameEvents *e){
    if(e->eat) audio_play_eat(a);
    if(e->booster) audio_play_booster(a);
    if(e->crash) audio_play_crash(a);
    if(e->level_clear) audio_play_level_clear(a);
    if(e->win) audio_play_win(a);
}

int main(){
    Game game;
    srand((unsigned)time(NULL));
    game_init(&game);

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Snake");
    SetTargetFPS(60);
    RenderAssets assets;
    if(!render_init(&assets)){
        CloseWindow();
        game_free(&game);
        return 1;
    }
    AudioState audio;
    audio_init(&audio);
    bool muted = false;

    while(!WindowShouldClose() && game.state != STATE_GOODBYE){
        GameInput in = read_input();
        game_update(&game, &in, GetFrameTime());
        play_sounds(&audio, &game.events);
        audio_update(&audio);      /* keeps the music playing */
        if(IsKeyPressed(KEY_M)){
            muted = !muted;
            SetMasterVolume(muted ? 0.0f : 1.0f);
        }
        render_game(&game, &assets);
    }
    audio_close(&audio);
    render_close(&assets);
    CloseWindow();

    game_free(&game);
    return 0;
}