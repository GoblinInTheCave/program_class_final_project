# Snake: Game Specification (v1.0)

NCKU CSIE Program Design (I) final project. Deadline: January 7, 2027, 23:59 (Taiwan time).

- **[Course]** marks a course requirement. It cannot be changed.
- Everything else is our design and can be changed if both members agree.
- Section 11 records our design decisions.
- AI use: Claude (Anthropic) wrote this document. GoblinInTheCave made the decisions in section 11.

## 1. Overview

A Snake game in C with Raylib, playable in the browser on itch.io. The player chooses the map size, clears three levels, and picks up mystery boosters along the way.

## 2. Screens

| State | What the player sees | Leaves when |
| --- | --- | --- |
| `MENU` | Title, width and length input | Enter with a valid size -> `READY` |
| `READY` | The map, snake not moving yet | First valid direction key -> `PLAYING` |
| `PLAYING` | The game | See sections 4 to 7 |
| `PAUSED` | "Paused" over the map | P -> `PLAYING` |
| `LEVEL_CLEAR` | Level score | Enter -> next level, `READY` |
| `GAME_OVER` / `WIN` | Final score, "Play again?" **[Course]** | Y -> `MENU`, N -> `GOODBYE` |
| `GOODBYE` | "Thanks for playing" | Desktop: the program closes. Web: the screen stays, because a page cannot close itself |

## 3. Controls

| Key | Action |
| --- | --- |
| W A S D | Up, left, down, right **[Course]** |
| 0-9, Backspace, Tab | Edit the map size, switch field |
| Enter | Confirm |
| P | Pause or resume |
| Y / N | Play again or quit |

- A key for the direction opposite to the current one is ignored.
- Up to 2 turns are remembered, and one is used per step, so fast turns are not lost.

## 4. Map

- Width and length are entered separately and may differ. The minimum is 5 **[Course]**. The maximum is 40 x 25, so that cells stay visible.
- An invalid size shows a message and stays on the menu.
- The grid is allocated with `malloc` and freed when a game ends **[Course]**.
- Positions of food and obstacles come from `rand()` **[Course]**. `srand(time(NULL))` is called once, in `main`.
- There is always exactly one food item on the map.

**Obstacles**

- The number per level is a percentage of the map area, rounded down (section 7).
- The start zone stays empty: the 3 starting cells of the snake and the 2 cells in front of it.
- An obstacle is skipped if it would split the free cells into separate regions.

**Choosing a food cell**

1. List every empty cell that has at least 2 neighbours that are not a wall or an obstacle. This avoids food in a dead end.
2. If the list is empty, list every empty cell instead.
3. Pick one with `rand() % count`. Never retry random positions in a loop, because a full map would freeze the game.
4. If no cell is empty, the level is cleared.

## 5. Snake

- Starts with length 3, on the middle row, facing right.
- Moves one cell per step. The step time does not depend on the frame rate.
- Eating any food adds 1 segment **[Course]**.
- It crashes when the head enters a wall, an obstacle, or its own body **[Course]**.
- Entering the cell that the tail leaves in the same step is allowed, unless the snake is growing in that step.

**Order of one step**

1. Take the next turn from the queue.
2. Compute the new head cell.
3. If it is a crash, handle it (below) and stop.
4. Move, and grow if there is food in the cell.
5. If food was eaten: add score, apply the booster if any, check the level goal, place new food.

**Crash**

- Lives go down by 1. At 0 lives, the game is over.
- Otherwise the snake returns to the start with length 3 in state `READY`. Score, level and food count are kept, and active boosters end.
- If food lies under the new snake, the food is moved.

## 6. Boosters

- Each new food is a mystery food with a 30% chance. It looks different from normal food.
- When it is eaten, `rand()` chooses one of the three types with equal chance **[Course]**.

| Type | Effect **[Course]** | Our rule |
| --- | --- | --- |
| Speed Booster | Faster for a while | Step time x 0.6 for 5 seconds. A second one restarts the timer and does not stack |
| Size Reducer | Shorter snake | Removes 3 segments, but never below length 3 |
| Extra Life | One more life | +1 life, up to 5. The game starts with 3 |

- The timer only runs in `PLAYING`.
- The screen shows the name of the booster, the time left, and the lives.

## 7. Levels, winning and score

| Level | Step time | Obstacles |
| --- | --- | --- |
| 1 | 0.20 s | 0% |
| 2 | 0.16 s | 4% |
| 3 | 0.12 s | 8% |

- Food needed per level: `area / 10`, but at least 3 and at most 10.
- A new level resets the snake, the obstacles and the active boosters. Score and lives are kept.
- Clearing level 3 wins the game **[Course: a win condition]**.
- Each food gives `10 x level` points.

## 8. Graphics and sound

- Pixel-art style. Sprites are 8 x 8 pixels and share one small colour palette.
- Sprites are scaled by whole numbers with no smoothing (`TEXTURE_FILTER_POINT`), so pixels stay sharp.
- Sprites needed: snake head, body, corner and tail, food, mystery food, obstacle, wall, floor, heart.
- Text uses Raylib's built-in font, which is already a pixel font.
- The window is 1024 x 720. The top 72 pixels show score, level, lives and the active booster.
- The cell size is the largest multiple of 8 that fits the map and its wall border. The map is centred.
- The snake slides smoothly between cells.
- Sounds: eat, booster, crash, level clear, win, and looping music. M turns sound off or on.
- Every asset must have a licence that allows our use, and is credited in the README.
- All text on screen is in English **[Course]**.

## 9. Architecture

All source files are in `src/`.

| File | Owner | Job |
| --- | --- | --- |
| `types.h`, `config.h` | Both | Shared types, tunable values |
| `snake.c/.h` | Member A | Body, moving, growing, shrinking |
| `map.c/.h` | Member A | Grid, obstacles, food position |
| `game.c/.h` | Member A | States, rules, levels, score |
| `render.c/.h` | Member A | All drawing |
| `main.c` | Member A | Window, input, main loop |
| `booster.c/.h` | Member B | The three boosters |
| `audio.c/.h` | Member B | Sounds and music |

**Rules**

- No global variables **[Course]**. All state is inside `Game` and is passed by pointer.
- `main` stays short and only calls functions **[Course]**.
- `snake`, `map`, `game` and `booster` never call Raylib. `render` never changes the game.
- `game` does not play sounds. It sets bits in `events`, and `main` passes them to `audio`.
- Numbers that can be tuned live in `config.h`, so the live change in the video is easy.
- The web build uses `emscripten_set_main_loop_arg` to pass our state without globals.
- A change to a shared header needs both members to agree first.

### Shared interfaces

This is the plan from the start of the project. Some names changed later, for example in the audio module. The headers in `src/` are the final version.

```c
/* ===== config.h ===== */
#define MAP_MIN_SIZE        5
#define MAP_MAX_WIDTH       40
#define MAP_MAX_HEIGHT      25
#define SNAKE_START_LENGTH  3
#define LEVEL_COUNT         3
#define START_LIVES         3
#define MAX_LIVES           5
#define MYSTERY_PERCENT     30
#define SPEED_FACTOR        0.6f
#define SPEED_SECONDS       5.0f
#define SHRINK_SEGMENTS     3
#define TURN_QUEUE_SIZE     2

/* ===== types.h ===== */
#include <stdbool.h>
typedef struct { int y, x; } Point;   /* {y, x}, same order as cells[y][x]; (0, 0) is top left */

/* ===== snake.h ===== */
typedef struct {
    Point *body;          /* malloc'd array, body[0] is the head */
    int length;
    int capacity;         /* width * height of the map */
    Point dir;            /* current direction, {y, x}, e.g. {0, 1} is right */
    Point old_tail;       /* tail before the last step, for smooth drawing */
} Snake;

bool snake_init(Snake *s, int capacity);              /* false if malloc fails */
void snake_reset(Snake *s, Point head);               /* start length, facing right */
void snake_step(Snake *s, bool grow);                 /* move one cell */
bool snake_contains(const Snake *s, Point p);
void snake_shrink(Snake *s, int count);               /* never below start length */
void snake_free(Snake *s);

/* ===== map.h ===== */
typedef enum { CELL_EMPTY, CELL_OBSTACLE, CELL_FOOD, CELL_MYSTERY } CellType;
typedef struct {
    int width, height;
    CellType **cells;     /* malloc'd, use cells[y][x] */
} Map;

bool map_init(Map *m, int width, int height);         /* false if malloc fails */
void map_clear(Map *m);
bool map_inside(const Map *m, Point p);
Point map_start_head(const Map *m);                   /* start position of the head */
void map_place_obstacles(Map *m, int count);
bool map_place_food(Map *m, const Snake *s);          /* false if the map is full */
void map_free(Map *m);

/* ===== booster.h ===== */
typedef enum { BOOSTER_NONE, BOOSTER_SPEED, BOOSTER_SHRINK, BOOSTER_LIFE } BoosterType;
typedef struct {
    BoosterType last;     /* last booster received, for the screen */
    float speed_left;     /* seconds left of the speed effect */
} BoosterState;

void booster_reset(BoosterState *b);
BoosterType booster_roll(void);                       /* uses rand() */
void booster_apply(BoosterState *b, BoosterType type, Snake *s, int *lives);
void booster_update(BoosterState *b, float dt);       /* count down the timer */
float booster_step_factor(const BoosterState *b);     /* SPEED_FACTOR or 1.0 */

/* ===== game.h ===== */
typedef enum {
    STATE_MENU, STATE_READY, STATE_PLAYING, STATE_PAUSED,
    STATE_LEVEL_CLEAR, STATE_GAME_OVER, STATE_WIN, STATE_GOODBYE
} GameState;

typedef enum {            /* bits, can be combined with | */
    EVENT_EAT = 1, EVENT_BOOSTER = 2, EVENT_CRASH = 4,
    EVENT_LEVEL_CLEAR = 8, EVENT_WIN = 16
} GameEvent;

typedef struct {          /* what the player pressed in this frame */
    Point dir;            /* {0, 0} if no direction key */
    int digit;            /* 0-9, or -1 */
    bool backspace, tab, enter, pause, yes, no;
} GameInput;

typedef struct {
    GameState state;
    Map map;
    Snake snake;
    BoosterState booster;
    Point turns[TURN_QUEUE_SIZE];
    int turn_count;
    int menu_size[2];     /* width and length being typed */
    int menu_field;       /* 0 = width, 1 = length */
    int level, food_eaten, score, lives;
    float step_timer;
    unsigned events;      /* GameEvent bits set in this frame */
} Game;

void game_init(Game *g);
void game_update(Game *g, const GameInput *in, float dt);
float game_step_time(const Game *g);                  /* level speed * booster */
void game_free(Game *g);

/* ===== render.h ===== */
void render_game(const Game *g);

/* ===== audio.h ===== */
typedef struct Audio Audio;                           /* details stay in audio.c */
Audio *audio_create(void);
void audio_update(Audio *a, unsigned events);         /* call every frame */
void audio_toggle_mute(Audio *a);
void audio_destroy(Audio *a);
```

## 10. Done means

**Basic part**

- [ ] 5 x 5, 5 x 12 and 40 x 25 maps work. Sizes 4 and 41 are rejected.
- [ ] Walls, obstacles and the body each cause a crash. Moving into the leaving tail does not.
- [ ] Two quick turns within one step both work, and a reverse key does nothing.
- [ ] Each booster works, including: shrink at length 3, a second speed booster, life at the maximum.
- [ ] All 3 levels can be won, and "Play again" works 5 times in a row.
- [ ] No global variables, no compiler warnings with `-Wall -Wextra`, no memory leaks.

**Release**

- [ ] The web build runs on itch.io in a private window, with sound after the first key press.
- [ ] README, both videos, the team table and the AI disclosure are finished, all in English.

## 11. Decisions

| Question | Decision (December 31, 2026) |
| --- | --- |
| How to win | Clear 3 levels |
| After losing a life | Restart at length 3, keep score and progress |
| Can the player see the booster type before eating? | No, it is a mystery |
| Special feature | None |
| Visual style | Pixel art |
| Game title | The Snake That Can't Pass Level 3 |

## 12. Cut order if time is short

Smooth movement, then music. Map, boosters, levels and the web build stay.
