#pragma once
#include <stdint.h>

// Tells one click from two. One click is only known once the time for a second has passed.
struct Clicks {
    static const uint32_t GAP_MS = 400;

    uint8_t count = 0;
    uint32_t last = 0;

    void click(uint32_t now) {
        count++;
        last = now;
    }
    void cancel() { count = 0; }
    // 2 or 1, once each; 0 while there is nothing to report. down: the button is pressed now,
    // so this may yet be a second click.
    int take(uint32_t now, bool down) {
        int n = count >= 2 ? 2 : count == 1 && !down && now - last >= GAP_MS ? 1 : 0;
        if (n) count = 0;
        return n;
    }
};
