/* Game struct, states, input and function declarations. */
/* AI use: the types and the function list were written by Claude (Anthropic), see docs/SPEC.md. */
#ifndef GAME_H
#define GAME_H

#include "map.h"
#include "snake.h"
#include "booster.h"
#include "config.h"

typedef enum {
    STATE_MENU, STATE_READY, STATE_PLAYING, STATE_PAUSED,
    STATE_LEVEL_CLEAR, STATE_GAME_OVER, STATE_WIN, STATE_GOODBYE
} GameState;

typedef struct {
    Point dir;     /* {0, 0} if no direction key */
    int digit;     /* 0 to 9, or -1 */
    bool enter, backspace, tab, pause, yes, no;
} GameInput;

/* What happened in this frame. main uses it to play sounds. */
typedef struct {
    bool eat, booster, crash, level_clear, win;
} GameEvents;

typedef struct {
    GameState state;
    GameEvents events;
    Map map;
    Snake snake;
    BoosterState booster;
    int level, food_eaten, score, lives;
    
    float step_progress;    /* 0 = just stepped, 1 = time for the next step */
    
    Point turns[TURN_QUEUE_SIZE];   /* turns waiting to be used */
    int turn_count;

    int menu_size[2];    /* width and length being typed */
    int menu_field;      /* 0 = width, 1 = length */
} Game;

bool game_start(Game *g,int width,int height);   /* false if malloc fails */
void game_turn(Game *g,Point dir);
void game_step(Game *g);
void game_free(Game *g);
float game_step_time(const Game *g);
void game_update(Game *g,const GameInput *in,float dt);    /* call once per frame */
int game_food_goal(const Game *g);               /* food needed in this level */
void game_init(Game *g);                         /* call once, opens the menu */
bool game_size_ok(const Game *g);                /* is the typed map size valid? */

#endif