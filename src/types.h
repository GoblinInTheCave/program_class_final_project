/* Shared basic types used by every module. */
/* AI use: the {y, x} version of Point was written by Claude (Anthropic) at GoblinInTheCave's request. */
#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>

typedef struct {
    int y,x;    /* {y, x}, same order as cells[y][x] */
} Point;

#endif
