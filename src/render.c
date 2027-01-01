/* All drawing: map, snake, menus and on-screen status. */
/*
 * AI use in this file (tool: Claude, Anthropic)
 * - Written by GoblinInTheCave: slide and the sliding head in draw_snake.
 * - Written by Claude: make_view, draw_body, the sliding tail, draw_center_text, draw_menu,
 *   draw_play, draw_booster, and the text in draw_hud.
 * - Sprite drawing was added by coldwater0325, see the AI-assisted notes below.
 * Verification: Claude checked screenshots of moving, turning and the menu.
 */
#include "raylib.h"
#include "render.h"
#include "config.h"

#define SPRITE_SIZE 8

enum {
    SPRITE_HEAD = 0,
    SPRITE_BODY,
    SPRITE_CORNER,
    SPRITE_TAIL,
    SPRITE_FOOD,
    SPRITE_MYSTERY,
    SPRITE_OBSTACLE,
    SPRITE_WALL,
    SPRITE_FLOOR,
    SPRITE_HEART
};

bool render_init(RenderAssets *a){
    a->loaded = false;
    a->sprites = LoadTexture("assets/sprites.png");
    if(a->sprites.id == 0) return false;
    SetTextureFilter(a->sprites, TEXTURE_FILTER_POINT);
    a->loaded = true;
    return true;
}

void render_close(RenderAssets *a){
    if(a->loaded){
        UnloadTexture(a->sprites);
        a->loaded = false;
    }
}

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

/* Draw one 8x8 sprite at grid cell (y, x) scaled to v.size.
   Raylib wants x first, so the order is swapped here. */
static void draw_sprite(const RenderAssets *a, View v, int y, int x, int index){
    Rectangle src = { (float)(index * SPRITE_SIZE), 0.0f, (float)SPRITE_SIZE, (float)SPRITE_SIZE };
    Rectangle dst = { (float)(v.left + x * v.size), (float)(v.top + y * v.size), (float)v.size, (float)v.size };
    DrawTexturePro(a->sprites, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
}
/*
 * AI-assisted: Added rotated sprite helper and direction-to-angle conversion.
 * Purpose: Rotate 8x8 snake sprites around the cell center without shifting out of grid.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Claude checked screenshots of the snake in all four directions.
 */
static void draw_sprite_rot(const RenderAssets *a, View v, float y, float x, int index, float angle){
    Rectangle src = { (float)(index * SPRITE_SIZE), 0.0f, (float)SPRITE_SIZE, (float)SPRITE_SIZE };
    float half = v.size / 2.0f;
    Rectangle dst = { (float)(v.left + x * v.size) + half, (float)(v.top + y * v.size) + half,
                      (float)v.size, (float)v.size };
    DrawTexturePro(a->sprites, src, dst, (Vector2){half, half}, angle, WHITE);
}

/* Base direction is right (0, 1) -> 0 deg, clockwise. */
static float dir_angle(int dy, int dx){
    if(dy == 0 && dx == 1)  return 0.0f;    /* right */
    if(dy == 1 && dx == 0)  return 90.0f;   /* down */
    if(dy == 0 && dx == -1) return 180.0f;  /* left */
    if(dy == -1 && dx == 0) return 270.0f;  /* up */
    return 0.0f;
}

static void draw_map(const Map *m, View v, const RenderAssets *a){
    /* Outer wall border around the map. */
    for(int y = -1; y <= m->height; y++){
        for(int x = -1; x <= m->width; x++){
            if(y == -1 || y == m->height || x == -1 || x == m->width){
                draw_sprite(a, v, y, x, SPRITE_WALL);
            }
        }
    }

    /* Floor first, then food or obstacle on top (transparent background). */
    for(int y = 0; y < m->height; y++){
        for(int x = 0; x < m->width; x++){
            draw_sprite(a, v, y, x, SPRITE_FLOOR);
            switch(m->cells[y][x]){
                case CELL_OBSTACLE: draw_sprite(a, v, y, x, SPRITE_OBSTACLE); break;
                case CELL_FOOD:     draw_sprite(a, v, y, x, SPRITE_FOOD);     break;
                case CELL_MYSTERY:  draw_sprite(a, v, y, x, SPRITE_MYSTERY);  break;
                default: break;
            }
        }
    }
}

/*
 * AI-assisted: Replaced rectangle snake rendering with rotated sprite rendering.
 * Purpose: Draw head, straight body, corners, and tail aligned with neighbor segments.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Claude checked screenshots of moving and turning.
 */
static float corner_angle(Point a, Point b){
    bool up    = (a.y == -1 || b.y == -1);
    bool down  = (a.y ==  1 || b.y ==  1);
    bool left  = (a.x == -1 || b.x == -1);
    bool right = (a.x ==  1 || b.x ==  1);
    if(up && right)   return 0.0f;
    if(right && down) return 90.0f;
    if(down && left)  return 180.0f;
    if(left && up)    return 270.0f;
    return 0.0f;
}

/* Position between two values: t = 0 is from, t = 1 is to. */
static float slide(int from, int to, float t){
    return from + (to-from)*t;
}

/* One body cell: straight or corner, depending on its two neighbours. */
static void draw_body(const RenderAssets *a, View v, Point front, Point cell, Point back){
    Point f = {front.y - cell.y, front.x - cell.x};
    Point b = {back.y - cell.y, back.x - cell.x};
    if(f.x == b.x || f.y == b.y){
        draw_sprite_rot(a, v, cell.y, cell.x, SPRITE_BODY, dir_angle(f.y, f.x));
    }else{
        draw_sprite_rot(a, v, cell.y, cell.x, SPRITE_CORNER, corner_angle(f, b));
    }
}

/* The body stays in its cells. Only the head and the tail slide (t = 0 to 1). */
static void draw_snake(const Snake *s, View v, const RenderAssets *a, float t){
    const Point *p = s->body;
    int last = s->length - 1;

    for(int i=1;i<last;i++) draw_body(a, v, p[i-1], p[i], p[i+1]);

    /* Tail: slides from old_tail to the last body cell. */
    Point from = s->old_tail;
    Point dir = {p[last].y - from.y, p[last].x - from.x};
    bool waiting = dir.y == 0 && dir.x == 0;          /* just grew */
    if(waiting || t >= 1){
        dir = (Point){p[last-1].y - p[last].y, p[last-1].x - p[last].x};
    }else{
        draw_body(a, v, p[last-1], p[last], from);    /* fills the gap before the tail */
    }
    draw_sprite_rot(a, v, slide(from.y, p[last].y, t), slide(from.x, p[last].x, t),
                    SPRITE_TAIL, dir_angle(dir.y, dir.x));

    draw_sprite_rot(a,v, slide(p[1].y, p[0].y, t), slide(p[1].x, p[0].x, t),SPRITE_HEAD, dir_angle(p[0].y-p[1].y, p[0].x-p[1].x));
}

/* Name of a new booster, then the seconds left of the speed booster. */
static void draw_booster(const BoosterState *b){
    if(b->notice_left > 0 && b->last == BOOSTER_SHRINK){
        DrawText("SHORTER!", 760, 22, 30, LIME);
    }else if(b->notice_left > 0 && b->last == BOOSTER_LIFE){
        DrawText("EXTRA LIFE!", 760, 22, 30, RED);
    }else if(b->speed_left > 0){
        DrawText(TextFormat("SPEED UP %.1f", b->speed_left), 760, 22, 30, GOLD);
    }
}

/*
 * AI-assisted: Updated draw_hud to render heart sprites for player lives.
 * Purpose: Replace plain "LIVES" text with pixel-art hearts sized to fit up to 5 lives.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Claude checked screenshots with 5 lives next to the SPEED text.
 */
static void draw_hud(const Game *g, const RenderAssets *a){
    DrawText(TextFormat("SCORE %d", g->score), 24, 22, 30, RAYWHITE);
    DrawText(TextFormat("LEVEL %d  FOOD %d/%d", g->level, g->food_eaten, game_food_goal(g)), 220, 22, 30, RAYWHITE);

    Rectangle src = { (float)(SPRITE_HEART * SPRITE_SIZE), 0.0f, (float)SPRITE_SIZE, (float)SPRITE_SIZE };
    float heart_size = 24.0f;
    float gap = 6.0f;
    for(int i = 0; i < g->lives; i++){
        Rectangle dst = { 560.0f + i * (heart_size + gap), 24.0f, heart_size, heart_size };
        DrawTexturePro(a->sprites, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    }

    draw_booster(&g->booster);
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
static void draw_play(const Game *g, const RenderAssets *a){
    View v = make_view(&g->map);
    draw_map(&g->map, v, a);

    bool moving = g->state == STATE_PLAYING || g->state == STATE_PAUSED;
    float t = (moving && g->step_progress < 1) ? g->step_progress : 1;
    draw_snake(&g->snake, v, a, t);

    draw_hud(g, a);
    if(g->state == STATE_READY) draw_center_text("PRESS W A S D TO START", 340, 40, RAYWHITE);
    if(g->state == STATE_PAUSED) draw_center_text("PAUSED - PRESS P", 340, 40, RAYWHITE);
    if(g->state == STATE_LEVEL_CLEAR) draw_center_text("LEVEL CLEAR - PRESS ENTER", 340, 40, GOLD);
    if(g->state == STATE_WIN) draw_center_text("YOU WIN!", 330, 60, GOLD);
    if(g->state == STATE_GAME_OVER) draw_center_text("GAME OVER", 330, 60, RAYWHITE);
    if(g->state == STATE_WIN || g->state == STATE_GAME_OVER){
        draw_center_text("PLAY AGAIN?  Y / N", 410, 30, RAYWHITE);
    }
}

void render_game(const Game *g, const RenderAssets *a){
    BeginDrawing();
    ClearBackground(BLACK);
    if(g->state == STATE_MENU) draw_menu(g);
    else draw_play(g,a);
    EndDrawing();
}