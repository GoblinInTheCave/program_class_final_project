/* Program entry: window, keyboard input and main loop. */
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "game.h"
#include "render.h"
#include "config.h"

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
    while(!WindowShouldClose()){
        GameInput in = read_input();
        game_update(&game, &in, GetFrameTime());
        
        render_game(&game, &assets);
    while(!WindowShouldClose() && game.state != STATE_GOODBYE){
        GameInput in = read_input();
        game_update(&game, &in, GetFrameTime());
        render_game(&game);
    }
    render_close(&assets);
    CloseWindow();

    game_free(&game);
    return 0;
}