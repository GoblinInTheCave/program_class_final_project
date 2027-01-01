/* Map struct, cell types and function declarations. */
/* AI use: the types and the function list were designed with Claude (Anthropic), see docs/SPEC.md. */
#ifndef MAP_H
#define MAP_H

#include "types.h"
#include "snake.h"

typedef enum {
    CELL_EMPTY,
    CELL_OBSTACLE,
    CELL_FOOD,
    CELL_MYSTERY
}CellType;

typedef struct {
    int width,height;
    CellType **cells;
}Map;

bool map_init(Map *m,int w,int h);
void map_clear(Map *m);
bool map_inside(const Map *m,Point p);
bool map_place_food(Map *m,const Snake *s);
void map_free(Map *m);

Point map_start_head(const Map *m);
void map_place_obstacles(Map *m,int count);

#endif