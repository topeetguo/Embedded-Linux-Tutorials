# 02 · Where does a mouse click come from?

[Read the walkthrough](https://www.topeet.com/pages/rk3568-linux-drivers-02) · [Watch the lesson](https://www.youtube.com/watch?v=2X5UX2KMgWo) · [Reference board](https://www.topeet.com/products/itop-rk3568-sbc)

Predict how many left-button press/release pairs occur in the six records in `sample`. Run these commands from the ep02 directory on a Linux host with a C compiler and the Linux userspace input header.

```sh
cc -std=c11 -Wall -Wextra -Werror click.c -o click
./click
```

Expected output

```text
left-button pairs = 1
7 checks passed
```

A motion report between the press and release leaves the button down. Inspect the filter on type and code before interpreting the value. Each test starts with the button up. The seven checks cover movement during a press, a held button, reversed order, a different button, two pairs, redundant or repeated values and an empty sequence.

**Experiment.** In a copy, remove only the UP record from sample. Compile again. Expect zero pairs and exit status 1 because the original check still expects one pair. Restore UP and repeat. Then change the motion value from 4 to 0. Why does the result stay the same?

All records are synthetic. The exercise opens no input devices and needs no special privileges. It assumes an uninterrupted stream and counts pairs only. A desktop may interpret a moving pointer as a drag. Real readers must also recover from lost events as described in the [kernel documentation](https://docs.kernel.org/input/event-codes.html).
