/* Program entry: window, keyboard input and main loop. */
#include <stdio.h>
#include "snake.h"

static void print_snake(const Snake *s) {
    for (int i = 0; i < s->length; i++) {
        printf("(%d,%d) ", s->body[i].x, s->body[i].y);
    }
    printf("\n");
}

int main(void) {
    Snake snake;
    if (!snake_init(&snake, 100)) return 1;

    snake_reset(&snake, (Point){2, 2});
    print_snake(&snake);

    snake_step(&snake, false);      /* move right */
    print_snake(&snake);

    snake.dir = (Point){0, 1};      /* turn down */
    snake_step(&snake, true);       /* move and grow */
    print_snake(&snake);

    snake_free(&snake);
    return 0;
}