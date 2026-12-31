/* The three boosters: Speed Booster, Size Reducer and Extra Life. */
#include "booster.h"
#include "config.h"
#include <stdlib.h> /* for rand() */

/*
 * AI-assisted: Implemented initial booster state reset logic.
 * Purpose: Clear the active booster record and remaining speed timer.
 * Verification: Tested via test_booster.c printing fields before/after reset.
 */
void booster_reset(BoosterState *b) {
    b->last = BOOSTER_NONE;
    b->speed_left = 0.0f;
}

/*
 * AI-assisted: Implemented random booster selection using rand().
 * Purpose: Return one of the three booster types with equal probability.
 * Verification: Rolled many times in test_booster.c to verify distribution.
 */
BoosterType booster_roll(void) {
    int roll = rand() % 3;
    if (roll == 0) {
        return BOOSTER_SPEED;
    } else if (roll == 1) {
        return BOOSTER_SHRINK;
    } else {
        return BOOSTER_LIFE;
    }
}
