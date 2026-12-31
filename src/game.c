/* Game rules: states, levels, score, lives and win or lose checks. */
/* Game rules: states, levels, score, lives and win or lose checks. */
#include "game.h"
#include "config.h"

/* Put the snake at the start and wait for a key. */
static void ready_snake(Game *g){
    snake_reset(&g->snake, map_start_head(&g->map));
    booster_reset(&g->booster);
    g->turn_count = 0;
    g->step_timer = 0;
    g->state = STATE_READY;
}

/* Set up the map, snake and food for the current level. */
static void begin_level(Game *g){
    int area = g->map.width * g->map.height;
    map_clear(&g->map);
    map_place_obstacles(&g->map, area*OBSTACLE_PERCENT*(g->level-1)/100);
    ready_snake(g);
    map_place_food(&g->map, &g->snake);
    g->food_eaten = 0;
}

/* Start again from level 1 on the same map size. */
static void new_run(Game *g){
    g->level = 1;
    g->score = 0;
    g->lives = START_LIVES;
    begin_level(g);
}

bool game_start(Game *g,int width,int height){
    if(!map_init(&g->map, width, height)) return false;
    if(!snake_init(&g->snake, width * height)){
        map_free(&g->map);
        return false;
    }
    new_run(g);
    return true;
}

void game_free(Game *g){
    snake_free(&g->snake);
    map_free(&g->map);
}

/* Remember a turn. Reverse turns and repeated keys are ignored. */
void game_turn(Game *g,Point dir){
    if(g->turn_count == TURN_QUEUE_SIZE) return;     /* queue is full */

    Point last = g->snake.dir;
    if(g->turn_count != 0) last = g->turns[g->turn_count-1];
    if((dir.x == last.x && dir.y == last.y) || (dir.x == -last.x && dir.y == -last.y)) return;
    g->turn_count++;
    g->turns[g->turn_count-1] = dir;
}

/* True if moving the head to p is a crash. */
static bool is_crash(const Game *g,Point p){
    const Snake *s = &g->snake;
    if(!map_inside(&g->map,p)) return true;
    if(g->map.cells[p.y][p.x] == CELL_OBSTACLE) return true;
    if(p.x == s->body[s->length-1].x && p.y == s->body[s->length-1].y) return false;
    return snake_contains(s, p);
}

/* Remove food under the restarted snake and place it somewhere else. */
static void move_covered_food(Game *g){
    for(int i=0;i<g->snake.length;i++){
        Point p = g->snake.body[i];
        if(g->map.cells[p.y][p.x] != CELL_EMPTY){
            g->map.cells[p.y][p.x] = CELL_EMPTY;
            map_place_food(&g->map, &g->snake);
        }
    }
}

/* Lose a life, then restart the snake or end the game. */
static void handle_crash(Game *g){
    g->lives--;
    if(g->lives <= 0){
        g->state = STATE_GAME_OVER;
        return;
    }
    ready_snake(g);
    move_covered_food(g);
}

/* Food needed to clear a level. Bigger maps need more. */
int game_food_goal(const Game *g){
    /* TODO 1: area / FOOD_AREA, but not below MIN_FOOD_GOAL
       and not above MAX_FOOD_GOAL */
}

/* The last level wins the game, the others wait for the next level. */
static void clear_level(Game *g){
    /* TODO 2: STATE_WIN if g->level == LEVEL_COUNT, otherwise STATE_LEVEL_CLEAR */
}

/* Score, booster and new food after the head entered a food cell. */
static void eat_food(Game *g,CellType food){    
    g->food_eaten++;
    g->score += POINTS_PER_FOOD * g->level;
    if(food == CELL_MYSTERY){
        booster_apply(&g->booster, booster_roll(), &g->snake, &g->lives);
    }
    bool placed = map_place_food(&g->map, &g->snake);
    if(g->food_eaten >= game_food_goal(g) || !placed) clear_level(g);
}

/* Move the snake by one cell and apply the rules. */
void game_step(Game *g){
    Snake *s = &g->snake;
    if(g->turn_count > 0){
        s->dir = g->turns[0];
        for(int i=0;i<g->turn_count-1;i++){
            g->turns[i] = g->turns[i+1];
        }
        g->turn_count--;
    }
    Point next = {s->body[0].y + s->dir.y, s->body[0].x + s->dir.x};
    if(is_crash(g,next)){
        handle_crash(g);
        return;
    }
    CellType cell = g->map.cells[next.y][next.x];
    bool ate = cell == CELL_FOOD || cell == CELL_MYSTERY;
    snake_step(s,ate);
    if(ate){
        g->map.cells[next.y][next.x] = CELL_EMPTY;
        eat_food(g,cell);
    }
}

/* Seconds per step: faster in later levels and with the speed booster. */
float game_step_time(const Game *g){
    float base = BASE_STEP_TIME - STEP_TIME_PER_LEVEL * (g->level - 1);
    return base * booster_step_factor(&g->booster);
}

/* Run the game for one frame. dt is the time since the last frame. */
void game_update(Game *g,const GameInput *in,float dt){
    bool pressed = in->dir.y != 0 || in->dir.x != 0;
    if(in->enter){
        /* TODO 3: GAME_OVER or WIN -> new_run(g)
                   LEVEL_CLEAR      -> level + 1, then begin_level(g) */
    }
    if(g->state == STATE_READY && pressed) g->state = STATE_PLAYING;
    if(g->state != STATE_PLAYING) return;

    if(pressed) game_turn(g,in->dir);
    booster_update(&g->booster,dt);
    /* TODO 1: add dt to step_timer. When it reaches game_step_time(g),
       set it back to 0 and call game_step(g) */
    g->step_timer += dt;
    if(g->step_timer >= game_step_time(g)){
        g->step_timer = 0;
        game_step(g);
    }
}