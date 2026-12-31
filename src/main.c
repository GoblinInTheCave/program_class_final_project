/* Program entry: window, keyboard input and main loop. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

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

static Point key_to_dir(char key) {
    switch (key) {
        case 'w': return (Point){-1, 0};
        case 's': return (Point){1, 0};
        case 'a': return (Point){0, -1};
        case 'd': return (Point){0, 1};
        default:  return (Point){0, 0};
    }
}

int main(void) {
    Game game;
    char key;
    srand((unsigned)time(NULL));
    if (!game_start(&game, 8, 5)) return 1;

    while (game.state != STATE_GAME_OVER) {
        print_game(&game.map, &game.snake);
        printf("score %d  lives %d  length %d  booster %d\n",
               game.score, game.lives, game.snake.length, game.booster.last);
        printf("w/a/s/d, q to quit: ");
        if (scanf(" %c", &key) != 1 || key == 'q') break;

        Point dir = key_to_dir(key);
        if (dir.y == 0 && dir.x == 0) continue;   /* not a direction key */
        game_turn(&game, dir);
        game_step(&game);
    }
    printf("Game over, score %d\n", game.score);

    game_free(&game);
    return 0;
}