#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "src/booster.h"

int main(void) {
    srand((unsigned int)time(NULL));

    BoosterState b = { BOOSTER_SPEED, 4.5f, 0.0f };
    printf("Before reset: last=%d, speed_left=%.1f\n", b.last, b.speed_left);

    booster_reset(&b);
    printf("After reset:  last=%d, speed_left=%.1f\n", b.last, b.speed_left);

    printf("Rolling 10 times: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", booster_roll());
    }
    printf("\n");

    return 0;
}