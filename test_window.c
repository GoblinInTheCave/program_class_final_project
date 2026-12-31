/* Small test: open a window and move a square with WASD. */
#include "raylib.h"

int main(void) {
    InitWindow(640, 400, "Raylib test");
    SetTargetFPS(60);
    float x = 300, y = 180;
    float speed = 200;                   /* pixels per second */

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();       /* seconds since the last frame */
        if (IsKeyDown(KEY_W)) y -= speed * dt;
        if (IsKeyDown(KEY_S)) y += speed * dt;
        if (IsKeyDown(KEY_A)) x -= speed * dt;
        if (IsKeyDown(KEY_D)) x += speed * dt;

        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangle((int)x, (int)y, 40, 40, GREEN);
        DrawText("WASD to move, ESC to quit", 20, 20, 20, RAYWHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}