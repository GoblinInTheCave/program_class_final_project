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

    snake_reset(&snake, (Point){2, 2});
    print_game(&map, &snake);

    snake_step(&snake, false);              /* move right */
    snake.dir = (Point){1, 0};              /* turn down */
    snake_step(&snake, true);               /* move and grow */
    map_place_food(&map, &snake);           /* one food */
    print_game(&map, &snake);

    int total = 1;                          /* fill the whole map */
    while (map_place_food(&map, &snake)) total++;
    print_game(&map, &snake);
    printf("total = %d\n", total);

    snake_free(&snake);
    map_free(&map);
    return 0;
}
