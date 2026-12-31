/* Game rules: states, levels, score, lives and win or lose checks. */
/* Game rules: states, levels, score, lives and win or lose checks. */
#include "game.h"
#include "config.h"

/* Set up the map, snake and food for the current level. */
static void begin_level(Game *g){
    int area = g->map.width * g->map.height;
    map_clear(&g->map);
    map_place_obstacles(&g->map, area*OBSTACLE_PERCENT*(g->level-1)/100);
    snake_reset(&g->snake, map_start_head(&g->map));
    booster_reset(&g->booster);
    map_place_food(&g->map, &g->snake);
    g->food_eaten = 0;
    g->state = STATE_READY;
}

bool game_start(Game *g,int width,int height){
    if(!map_init(&g->map, width, height)) return false;
    if(!snake_init(&g->snake, width * height)){
        map_free(&g->map);
        return false;
    }
    g->level = 1;
    g->score = 0;
    g->lives = START_LIVES;
    g->step_timer = 0;
    begin_level(g);
    return true;
}

void game_free(Game *g){
    snake_free(&g->snake);
    map_free(&g->map);
}

/* Change direction. Turning straight back is ignored. */
void game_turn(Game *g,Point dir){
    if(g->snake.dir.x == -dir.x && g->snake.dir.y == -dir.y) return;
    g->snake.dir.x = dir.x;
    g->snake.dir.y = dir.y;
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
    snake_reset(&g->snake, map_start_head(&g->map));
    booster_reset(&g->booster);
    move_covered_food(g);
    g->state = STATE_READY;
}

/* Score, booster and new food after the head entered a food cell. */
static void eat_food(Game *g,CellType food){
    g->food_eaten++;
    g->score += POINTS_PER_FOOD * g->level;
    if(food == CELL_MYSTERY){
        booster_apply(&g->booster, booster_roll(), &g->snake, &g->lives);
    }
    map_place_food(&g->map, &g->snake);
}

/* Move the snake by one cell and apply the rules. */
void game_step(Game *g){
    Snake *s = &g->snake;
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
void game_update(Game *g,Point dir,float dt){
    bool pressed = dir.y != 0 || dir.x != 0;
    if(g->state == STATE_READY && pressed) g->state = STATE_PLAYING;
    if(g->state != STATE_PLAYING) return;

    if(pressed) game_turn(g,dir);
    booster_update(&g->booster,dt);
    /* TODO 1: add dt to step_timer. When it reaches game_step_time(g),
       set it back to 0 and call game_step(g) */
    g->step_timer += dt;
    if(g->step_timer >= game_step_time(g)){
        g->step_timer = 0;
        game_step(g);
    }
}