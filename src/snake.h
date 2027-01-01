/* Snake struct and function declarations. */
/* AI use: the struct and the function list were designed with Claude (Anthropic), see docs/SPEC.md. */
#ifndef SNAKE_H
#define SNAKE_H

#include "types.h"

typedef struct {
    Point *body;
    int length;
    int capacity;
    Point dir;
    Point old_tail;
} Snake;

bool snake_init(Snake *s,int capacity);
void snake_reset(Snake *s, Point head);
bool snake_contains(const Snake *s, Point p);
void snake_step(Snake *s, bool grew);
void snake_free(Snake *s);
void snake_shrink(Snake *s, int count);

#endif