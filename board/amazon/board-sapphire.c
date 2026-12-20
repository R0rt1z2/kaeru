//
// SPDX-FileCopyrightText: 2026 R0rt1z2 <roger@r0rt1z2.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//

#include "include/mt8516-common.h"

#define LED_BLUE    0x1
#define LED_GREEN   0x2
#define LED_RED     0x4
#define FRAME_DELAY 500

static const uint8_t anim_colors[] = {
    LED_RED,
    LED_RED | LED_GREEN,
    LED_GREEN,
    LED_GREEN | LED_BLUE,
    LED_BLUE,
    LED_RED | LED_BLUE,
};

static inline int mt_get_gpio_in(uint32_t pin) {
    return ((int (*)(uint32_t))(MT_GET_GPIO_IN_FUNC_ADDR|1))(pin);
}

static inline void aw9120_solid_led(uint8_t color, int all) {
    ((void (*)(uint8_t, int))(AW9120_SOLID_LED_FUNC_ADDR|1))(color, all);
}

static int led_thread(void* arg) {
    while (true) {
        for (uint32_t i = 0; i < ARRAY_SIZE(anim_colors); i++) {
            aw9120_solid_led(anim_colors[i], 0);
            mdelay(FRAME_DELAY);
        }
    }

    return 0;
}

void device_early_init(void) {
    // Do not set the LED color to green in fastboot mode.
    FORCE_RETURN(FB_LED_GREEN_FUNC_CALLER_ADDR, 0);
}

void device_boot_keys(bool *up, bool *down) {
    // Echo Link only has an action button, so there is no recovery key. Hold
    // it at boot to drop into fastboot. It is active low.
    *up = false;
    *down = mt_get_gpio_in(GPIO_KEY_ACTION) == 0;

    printf("Action button: %d\n", *down);
}

void device_fastboot_init(void) {
    // Kick off our LED animation.
    thread_t *thr = thread_create("led_thread", led_thread, NULL,
                                  LOW_PRIORITY, DEFAULT_STACK_SIZE);
    if (thr) thread_resume(thr);
}

void device_fastboot_cmd_reboot(const char *arg, void *data, unsigned sz) {
    // Turn off the LED, we don't want it to stay on after reboot.
    aw9120_solid_led(0, 0);
}
