/* All drawing: map, snake, menus and on-screen status. */
#include "raylib.h"
#include "render.h"
#include "config.h"

/* Where the map is on the screen. */
typedef struct {
    int size;         /* pixels per cell */
    int left, top;    /* screen position of cell (0, 0) */
} View;

/* Largest multiple of 8 that fits the map and a wall of one cell around it. */
static View make_view(const Map *m){
    View v;
    int by_width = WINDOW_WIDTH / (m->width + 2);
    int by_height = (WINDOW_HEIGHT - HUD_HEIGHT) / (m->height + 2);
    v.size = (by_width < by_height ? by_width : by_height) / 8 * 8;
    v.left = (WINDOW_WIDTH - v.size * m->width) / 2;
    v.top = HUD_HEIGHT + (WINDOW_HEIGHT - HUD_HEIGHT - v.size * m->height) / 2;
    return v;
}

/* Raylib wants x first, so the order is swapped only here. */
static void draw_cell(View v,int y,int x,Color color){
    DrawRectangle(v.left + x * v.size, v.top + y * v.size, v.size - 1, v.size - 1, color);
}

static Color cell_color(CellType c){
    switch(c){
        case CELL_OBSTACLE: return GRAY;
        case CELL_FOOD:     return RED;
        case CELL_MYSTERY:  return GOLD;
        default:            return (Color){30, 34, 42, 255};
    }
}

static void draw_map(const Map *m,View v){
    DrawRectangle(v.left - v.size, v.top - v.size,
                  v.size * (m->width + 2), v.size * (m->height + 2), DARKGRAY);
    /* TODO 2: two loops, draw_cell every cell with cell_color(m->cells[y][x]) */
    for(int i=0;i<m->height;i++){
        for(int j=0;j<m->width;j++){
            draw_cell(v,i,j,cell_color(m->cells[i][j]));
        }
    }
}

static void draw_snake(const Snake *s,View v){
    /* TODO 3: draw_cell every body part, GREEN for the body and LIME for the head */
    draw_cell(v,s->body[0].y,s->body[0].x,LIME);
    for(int i=1;i<s->length;i++){
        draw_cell(v,s->body[i].y,s->body[i].x,GREEN);
    }
}

static void draw_hud(const Game *g){
    DrawText(TextFormat("SCORE %d", g->score), 24, 22, 30, RAYWHITE);
    DrawText(TextFormat("LEVEL %d  FOOD %d/%d", g->level, g->food_eaten, game_food_goal(g)), 220, 22, 30, RAYWHITE);
    DrawText(TextFormat("LIVES %d", g->lives), 600, 22, 30, RAYWHITE);
    if(g->booster.speed_left > 0){
        DrawText(TextFormat("SPEED %.1f", g->booster.speed_left), 760, 22, 30, GOLD);
    }
}

static void draw_center_text(const char *text,int y,int size,Color color){
    DrawText(text, (WINDOW_WIDTH - MeasureText(text, size)) / 2, y, size, color);
}

/* The menu: type the width and length of the map. */
static void draw_menu(const Game *g){
    draw_center_text("SNAKE", 130, 90, GREEN);
    draw_center_text(TextFormat("WIDTH  %d", g->menu_size[0]), 300, 40, g->menu_field == 0 ? GOLD : RAYWHITE);
    draw_center_text(TextFormat("LENGTH  %d", g->menu_size[1]), 360, 40, g->menu_field == 1 ? GOLD : RAYWHITE);
    draw_center_text("0-9 AND BACKSPACE: EDIT   TAB: SWITCH   ENTER: START", 480, 24, GRAY);
    if(!game_size_ok(g)){
        draw_center_text(TextFormat("WIDTH MUST BE %d-%d, LENGTH %d-%d",
            MAP_MIN_SIZE, MAP_MAX_WIDTH, MAP_MIN_SIZE, MAP_MAX_HEIGHT), 540, 24, RED);
    }
}

/* The map, the snake and the message for the current state. */
static void draw_play(const Game *g){
    View v = make_view(&g->map);
    draw_map(&g->map, v);
    draw_snake(&g->snake, v);
    draw_hud(g);
    if(g->state == STATE_READY) draw_center_text("PRESS W A S D TO START", 340, 40, RAYWHITE);
    if(g->state == STATE_PAUSED) draw_center_text("PAUSED - PRESS P", 340, 40, RAYWHITE);
    if(g->state == STATE_LEVEL_CLEAR) draw_center_text("LEVEL CLEAR - PRESS ENTER", 340, 40, GOLD);
    if(g->state == STATE_WIN) draw_center_text("YOU WIN!", 330, 60, GOLD);
    if(g->state == STATE_GAME_OVER) draw_center_text("GAME OVER", 330, 60, RAYWHITE);
    if(g->state == STATE_WIN || g->state == STATE_GAME_OVER){
        draw_center_text("PLAY AGAIN?  Y / N", 410, 30, RAYWHITE);
    }
}

void render_game(const Game *g){
    BeginDrawing();
    ClearBackground(BLACK);
    if(g->state == STATE_MENU) draw_menu(g);
    else draw_play(g);
    EndDrawing();
}