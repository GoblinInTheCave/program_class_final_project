/* Snake body: moving, growing, shrinking and self-collision checks. */
/*
 * AI use in this file (tool: Claude, Anthropic)
 * - Written by GoblinInTheCave: the movement and growth in snake_step, and snake_contains.
 * - Written by Claude: snake_init, snake_reset and snake_free.
 * - Written together: GoblinInTheCave wrote the first snake_shrink, Claude suggested the
 *   minimum length, the capacity check in snake_step and the use of old_tail.
 * - Claude changed the coordinates from {x, y} to {y, x} at GoblinInTheCave's request.
 * Verification: GoblinInTheCave printed the snake before and after each step and compared it
 * with the expected positions. Claude reviewed the code and ran automated tests.
 */
#include <stdlib.h>
#include "snake.h"
#include "config.h"

bool snake_init(Snake *s,int capacity){
    s->body = malloc(capacity*sizeof(Point));
    s->length = 0;
    s->capacity = capacity;
    return s->body != NULL;
}
void snake_reset(Snake *s, Point head){
    s->length = SNAKE_START_LENGTH;
    s->dir = (Point){0,1};
    for(int i=0;i<s->length;i++){
        s->body[i] = (Point){head.y,head.x - i};
    }
    s->old_tail = s->body[s->length-1];
}
void snake_step(Snake *s, bool grew){
    s->old_tail = s->body[s->length-1];
    if(grew && s->length<s->capacity) s->length++;
    for(int i=s->length-1;i>=1;i--){
        s->body[i] = s->body[i-1];
    }
    s->body[0].x += s->dir.x;
    s->body[0].y += s->dir.y;
}
void snake_free(Snake *s){
    free(s->body);
    s->body = NULL;
}
bool snake_contains(const Snake *s, Point p) {
    for(int i=0;i<s->length;i++){
        if(s->body[i].x == p.x && s->body[i].y == p.y) return true;
    }
    return false;
}
void snake_shrink(Snake *s, int count){
    s->length -= count;
    if(s->length < SNAKE_START_LENGTH){
        s->length = SNAKE_START_LENGTH;
    }
    s->old_tail = s->body[s->length-1];
}