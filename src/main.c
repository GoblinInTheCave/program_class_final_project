/* Program entry: window, keyboard input and main loop. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"
#include "map.h"

static char cell_char(CellType c) {
    switch (c) {
        case CELL_OBSTACLE: return '#';
        case CELL_FOOD:     return 'F';
        case CELL_MYSTERY:  return '?';
        default:            return '.';
    }
}

static void print_game(const Map *m, const Snake *s) {
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            Point p = {y, x};
            printf("%c ", snake_contains(s, p) ? 'O' : cell_char(m->cells[y][x]));
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    Map map;
    Snake snake;
    srand((unsigned)time(NULL));
    if (!map_init(&map, 8, 5)) return 1;
    if (!snake_init(&snake, 8 * 5)) return 1;

    map_place_obstacles(&map, 5);           /* 5 obstacles and one food */
    snake_reset(&snake, map_start_head(&map));
    map_place_food(&map, &snake);
    print_game(&map, &snake);

    map_clear(&map);                        /* too many: only the start zone stays empty */
    map_place_obstacles(&map, 100);
    print_game(&map, &snake);
    printf("tail cell empty: %d\n", map.cells[2][2] == CELL_EMPTY);

    snake_free(&snake);
    map_free(&map);
    return 0;
}
