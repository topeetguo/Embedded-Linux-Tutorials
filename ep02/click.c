/* Lesson 02. Replay synthetic Linux input records in memory. */
#include <linux/input.h>
#include <stdbool.h>
#include <stdio.h>

static unsigned count_pairs(const struct input_event events[], size_t n)
{
    bool down = false;
    unsigned pairs = 0;
    for (size_t i = 0; i < n; ++i) {
        const struct input_event *e = &events[i];
        if (e->type != EV_KEY || e->code != BTN_LEFT)
            continue;
        if (e->value == 1)
            down = true;
        else if (e->value == 0 && down) {
            ++pairs;
            down = false;
        }
    }
    return pairs;
}

#define EVENT(t, c, v) { .type = (t), .code = (c), .value = (v) }
#define DOWN EVENT(EV_KEY, BTN_LEFT, 1)
#define UP EVENT(EV_KEY, BTN_LEFT, 0)
#define REPORT EVENT(EV_SYN, SYN_REPORT, 0)
#define COUNT(a) count_pairs((a), sizeof(a) / sizeof((a)[0]))

int main(void)
{
    const struct input_event sample[] = {
        DOWN, REPORT, EVENT(EV_REL, REL_X, 4), REPORT, UP, REPORT
    };
    const struct input_event held[] = { DOWN, REPORT };
    const struct input_event reversed[] = { UP, REPORT, DOWN, REPORT };
    const struct input_event right[] = {
        EVENT(EV_KEY, BTN_RIGHT, 1), REPORT, EVENT(EV_KEY, BTN_RIGHT, 0), REPORT
    };
    const struct input_event twice[] = { DOWN, REPORT, UP, REPORT, DOWN, REPORT, UP, REPORT };
    const struct input_event noise[] = { DOWN, DOWN, EVENT(EV_KEY, BTN_LEFT, 2), UP, UP };
    const unsigned result = COUNT(sample);
    printf("left-button pairs = %u\n", result);
    if (result != 1 || COUNT(held) || COUNT(reversed) || COUNT(right)
        || COUNT(twice) != 2 || COUNT(noise) != 1 || count_pairs(NULL, 0))
        return 1;
    puts("7 checks passed");
    return 0;
}
