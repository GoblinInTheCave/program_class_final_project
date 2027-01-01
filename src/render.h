/* Drawing function declarations and sprite assets. */
#ifndef RENDER_H
#define RENDER_H

#include <stdbool.h>
#include "raylib.h"
#include "game.h"

/*
 * AI-assisted: Added RenderAssets struct and init/close declarations.
 * Purpose: Load and pass the shared sprite sheet by pointer without globals.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Used in render.c and main.c.
 */
typedef struct {
    Texture2D sprites;   /* 80x8 sprite sheet: 10 frames of 8x8 pixels */
    bool loaded;
} RenderAssets;

bool render_init(RenderAssets *a);
void render_close(RenderAssets *a);
void render_game(const Game *g, const RenderAssets *a);

#endif