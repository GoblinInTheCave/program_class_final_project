/* Program entry: window, keyboard input and main loop. */
#include <stdio.h>
#include "snake.h"
#include "map.h"

static void print_game(const Map *m, const Snake *s) {
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            Point p = {x, y};
            if (snake_contains(s, p)) printf("O ");
            else if (m->cells[y][x] == CELL_EMPTY) printf(". ");
            else printf("# ");
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    Map map;
    Snake snake;
    if (!map_init(&map, 8, 5)) return 1;
    if (!snake_init(&snake, 8 * 5)) return 1;

    snake_reset(&snake, (Point){2, 2});
    print_game(&map, &snake);

    snake_step(&snake, false);      /* move right */
    snake.dir = (Point){0, 1};      /* turn down */
    snake_step(&snake, true);       /* move and grow */
    print_game(&map, &snake);

    printf("%d %d\n", map_inside(&map, (Point){7, 4}),
                      map_inside(&map, (Point){8, 4}));

    snake_free(&snake);
    map_free(&map);
    return 0;
}