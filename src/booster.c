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

/*
 * AI-assisted: Implemented booster_update.
 * Purpose: Count down speed_left by dt while active and clamp it to 0.0f.
 * Verification: Pending compilation with teammate's config.h and snake.h updates.
 */
void booster_update(BoosterState *b, float dt)
{
    if (b->speed_left > 0.0f) {
        b->speed_left -= dt;
        if (b->speed_left < 0.0f) {
            b->speed_left = 0.0f;
        }
    }
}

/*
 * AI-assisted: Implemented booster_step_factor.
 * Purpose: Return SPEED_FACTOR while speed booster is active, otherwise 1.0f.
 * Verification: Pending compilation with teammate's config.h constants.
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
 * Verification: Pending compilation and linking with teammate's snake_shrink().
 */
void booster_apply(BoosterState *b, BoosterType type, Snake *s, int *lives)
{
    b->last = type;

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