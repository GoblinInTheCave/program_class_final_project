/* Map struct, cell types and function declarations. */
#ifndef MAP_H
#define MAP_H

#include "types.h"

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
bool map_inside(Map *m,Point p);
void map_free(Map *m);

#endif