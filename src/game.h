/* Game struct, states, input and function declarations. */
#ifndef GAME_H
#define GAME_H

#include "map.h"
#include "snake.h"
#include "booster.h"

typedef enum {
    STATE_MENU, STATE_READY, STATE_PLAYING, STATE_PAUSED,
    STATE_LEVEL_CLEAR, STATE_GAME_OVER, STATE_WIN, STATE_GOODBYE
} GameState;

typedef struct {
    GameState state;
    Map map;
    Snake snake;
    BoosterState booster;
    int level, food_eaten, score, lives;
} Game;

bool game_start(Game *g,int width,int height);   /* false if malloc fails */
void game_turn(Game *g,Point dir);
void game_step(Game *g);
void game_free(Game *g);


#endif