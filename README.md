# TOPEET Embedded · Linux driver workshops

## 01 · Why does the LED stay dark?

[Watch the 6:45 lesson](https://www.youtube.com/watch?v=8_dTzuEx0vQ) · [Reference board](https://www.topeet.com/products/itop-rk3568-sbc)

Run this exercise on your host computer. It only changes local variables. No board, root access or kernel headers are needed.

1. At [00:42](https://youtu.be/8_dTzuEx0vQ?t=42), predict what setting bit 3 in 0xA5 will do.
2. Save the example as `led.c`. Build and run it with `cc -std=c11 -Wall -Wextra led.c -o led && ./led`.
3. At [02:03](https://youtu.be/8_dTzuEx0vQ?t=123), compare the simulated raw pin states with the active-low circuit.

```c
#include <stdio.h>
#include <assert.h>

int main(void)
{
    const unsigned original = 0xA5u;
    const unsigned mask = 1u << 3;
    const unsigned high = original | mask;
    const unsigned low = high & ~mask;
    assert((high ^ original) == mask);
    assert(low == original);
    printf("high=0x%02X low=0x%02X\n", high, low);
    for (unsigned pin = 0; pin <= 1; ++pin)
        printf("pin=%u LED=%s\n", pin, pin ? "off" : "on");
    return 0;
}
```

Expected output

```text
high=0xAD low=0xA5
pin=0 LED=on
pin=1 LED=off
```

**Challenge** Change the mask to select bit 1. Predict the output before running it again. The high value should become 0xA7. Why does the LED table stay the same? The loop tests raw pin levels independently of the mask.

## On the Linux target

Record the board revision, `uname -r`, `uname -m` and `ls /sys/class/leds/`. Compare these with the [fault investigation at 05:24](https://youtu.be/8_dTzuEx0vQ?t=324). Check the actual schematic and kernel driver before controlling any GPIO. The mask is illustrative and does not identify a physical pin.


## Lesson notes

[Read the written walkthrough for Lesson 01](https://www.topeet.com/pages/rk3568-linux-drivers-01) for the GPIO polarity explanation, target checks and troubleshooting steps.

## 02 · How does a mouse click reach your app?

[Run the C exercise](./ep02/) · [Read the walkthrough](https://www.topeet.com/pages/rk3568-linux-drivers-02) · [Watch the 5:30 lesson](https://www.youtube.com/watch?v=2X5UX2KMgWo)

Trace a button press through the Linux input subsystem. Count press and release pairs using synthetic records on a Linux computer. No physical device or special permissions are required.
