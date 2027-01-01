/* Booster types, state and function declarations. */
#ifndef BOOSTER_H
#define BOOSTER_H

#include "snake.h"

/*
 * AI-assisted: Added include guards and translated booster declarations from SPEC.md.
 * Purpose: Define BoosterType, BoosterState, and booster module function prototypes.
 * Verification: Compiled together with test_booster.c and src/booster.c without warnings.
 */
typedef enum { BOOSTER_NONE, BOOSTER_SPEED, BOOSTER_SHRINK, BOOSTER_LIFE } BoosterType;

typedef struct {
    BoosterType last;     /* last booster received, for the screen */
    float speed_left;     /* seconds left of the speed effect */
    float notice_left;    /* seconds left to show the booster name */
} BoosterState;

void booster_reset(BoosterState *b);
BoosterType booster_roll(void);                       /* uses rand() */
void booster_apply(BoosterState *b, BoosterType type, Snake *s, int *lives);
void booster_update(BoosterState *b, float dt);       /* count down the timer */
float booster_step_factor(const BoosterState *b);     /* SPEED_FACTOR or 1.0 */

#endif /* BOOSTER_H */
