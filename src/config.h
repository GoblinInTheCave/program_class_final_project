/* Tunable game values, such as speed, lives and booster settings. */
/*
 * AI use: most names and starting values were suggested by Claude (Anthropic).
 * GoblinInTheCave changed START_LIVES and MAX_LIVES after playing the game.
 */
#ifndef CONFIG_H
#define CONFIG_H

#define SNAKE_START_LENGTH 3
#define MYSTERY_PERCENT 30     /* chance that a food is a mystery food */
#define START_CLEAR_AHEAD 2     /* empty cells in front of the starting snake */
#define START_LIVES 3
#define MAX_LIVES 5
#define POINTS_PER_FOOD 10       /* multiplied by the level */
#define OBSTACLE_PERCENT 4       /* added for every level after the first */
#define SPEED_FACTOR 0.6f        /* step time is multiplied by this */
#define SPEED_SECONDS 5.0f
#define SHRINK_SEGMENTS 3
#define NOTICE_SECONDS 2.0f      /* how long the booster name stays on the screen */

#define BASE_STEP_TIME 0.20f      /* seconds per step in level 1 */
#define STEP_TIME_PER_LEVEL 0.04f /* every level is faster by this */
#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 720
#define HUD_HEIGHT 72             /* top bar with score and lives */
#define TURN_QUEUE_SIZE 2         /* turns remembered between steps */

#define LEVEL_COUNT 3
#define FOOD_AREA 10              /* one food for every 10 cells */
#define MIN_FOOD_GOAL 3
#define MAX_FOOD_GOAL 10

#define MAP_MIN_SIZE 5
#define MAP_MAX_WIDTH 40
#define MAP_MAX_HEIGHT 25

#define FOOD_MIN_OPEN 2           /* food needs this many open neighbours */

#endif

