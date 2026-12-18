#include "led.hpp"

#include <3ds.h>
#include <string.h>

namespace {

static bool green_led_played = false;

static bool led_hwc() {
    static bool tried = false;
    static bool hwc = false;
    if(!tried) {
        tried = true;
        hwc = R_SUCCEEDED(mcuHwcInit());
    }

    return hwc;
}

static Result led_set(const InfoLedPattern* pattern) {
    return led_hwc() ? MCUHWC_SetInfoLedPattern(pattern) : -1;
}

static void led_off() {
    InfoLedPattern pattern;
    memset(&pattern, 0, sizeof(pattern));
    pattern.loopDelay = 0xFF;
    led_set(&pattern);
}

Result led_pattern(u8 rgb, u8 delay, u8 smoothing, u8 loopDelay, u8 blinkSpeed, u32 blinks, u32 on, u32 off) {
    InfoLedPattern pattern;
    memset(&pattern, 0, sizeof(pattern));
    pattern.delay = delay;
    pattern.smoothing = smoothing;
    pattern.loopDelay = loopDelay;
    pattern.blinkSpeed = blinkSpeed;
    u8* colour;
    switch (rgb) {
    case 1:
        colour = pattern.redPattern;
        break;
    case 2:
        colour = pattern.greenPattern;
        break;
    case 3:
        colour = pattern.bluePattern;
        break;
    default:
        colour = pattern.redPattern;
        break;
    }

    u32 at = 0;
    for(u32 i = 0; i < blinks && at < 32; i++) {
        for(u32 j = 0; j < on && at < 32; j++) {
            colour[at++] = 0xFF;
        }

        at += off;
    }

    return led_set(&pattern);
}

void play(u8 rgb, u8 delay, u8 smoothing, u8 loopDelay, u8 blinkSpeed, u32 blinks, u32 on, u32 off) {
    led_pattern(rgb, delay, smoothing, loopDelay, blinkSpeed, blinks, on, off);
}

} // namespace

void ledBlue3(void)  { play(3, 0x50, 0x3C, 0xFF, 0x00, 4, 1, 1); }
void ledGreen5(void) {
    if (green_led_played) return;
    play(2, 0x50, 0x3C, 0xFF, 0x00, 6, 1, 1);
    green_led_played = true;
}

void ledRed3Blocking(void) {
    led_pattern(1, 0x50, 0x3C, 0xFF, 0x00, 4, 1, 1);
    svcSleepThread((s64)(321734227 * 1000ULL / (SYSCLOCK_ARM11 / 1000000ULL)));
    led_off();
}

void ledExit() {
    led_off();
}