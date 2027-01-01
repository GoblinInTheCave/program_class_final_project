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

static GameInput read_input(void){
    GameInput in;
    in.dir = read_direction();
    in.enter = IsKeyPressed(KEY_ENTER);
    return in;
}

int main(void){
    Game game;
    srand((unsigned)time(NULL));
    if(!game_start(&game, 16, 10)) return 1;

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
    }
    render_close(&assets);
    CloseWindow();

    game_free(&game);
    return 0;
}