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
    b->notice_left = 0.0f;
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

/*
 * AI-assisted: Implemented booster_update.
 * Purpose: Count down speed_left by dt while active and clamp it to 0.0f.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Claude tested that the timer stops at 0.
 */
void booster_update(BoosterState *b, float dt)
{
    if (b->speed_left > 0.0f) {
        b->speed_left -= dt;
        if (b->speed_left < 0.0f) {
            b->speed_left = 0.0f;
        }
    }
    if (b->notice_left > 0.0f) {
        b->notice_left -= dt;    /* AI-assisted: added by Claude for the booster name */
    }
}

/*
 * AI-assisted: Implemented booster_step_factor.
 * Purpose: Return SPEED_FACTOR while speed booster is active, otherwise 1.0f.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Claude tested the factor with and without the speed booster.
 */
float booster_step_factor(const BoosterState *b)
{
    if (b->speed_left > 0.0f) {
        return SPEED_FACTOR;
    }
    return 1.0f;
}

/*
 * AI-assisted: Implemented booster_apply.
 * Purpose: Record last booster and apply speed reset, shrink, or capped extra-life effect.
 * Verification: Compiled with -Wall -Wextra without warnings.
 *               Claude tested each booster, also at length 3 and at the most lives.
 */
void booster_apply(BoosterState *b, BoosterType type, Snake *s, int *lives)
{
    b->last = type;
    b->notice_left = NOTICE_SECONDS;

    switch (type) {
        case BOOSTER_SPEED:
            b->speed_left = SPEED_SECONDS;
            break;
        case BOOSTER_SHRINK:
            snake_shrink(s, SHRINK_SEGMENTS);
            break;
        case BOOSTER_LIFE:
            if (*lives < MAX_LIVES) {
                (*lives)++;
            }
            break;
        default:
            break;
    }
}