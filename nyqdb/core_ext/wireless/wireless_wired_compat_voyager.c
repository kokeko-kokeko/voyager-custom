#include QMK_KEYBOARD_H
#include "version.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

// module safe-guard
#if !(defined(KEYBOARD_zsa_wireless_voyager) || defined(KEYBOARD_zsa_voyager))
#    error "this file contains ZSA Voyager only magic number constants"
#endif

#include "core_ext/layer/virt_layer.h"

#include "wireless_wired_compat.h"

#define CONNECT_PROBE_INIT 149
#define CONNECT_PROBE_DELAY 251
#define CONNECT_PROBE_DELAY_EXTRA 1249

// only wireless side code, wired only basic nothing to do
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
#include "usb_util.h"
#include "status_layer.h"
#include "wireless.h"

static fast_timer_t update_trigger;

static bool usb_connected_cached;
static bool ble_connected_cached;
static bool ble_connecting_cached;
static uint8_t target_ble_bank_cached;
#endif

void press_wireless_ble_menu_key(bool pressed){
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    keyrecord_t record = {
        .event.pressed = pressed,
        .event.time = timer_read()
    };

    process_record_wireless(BLE_MENU, &record);
#endif
}

void press_wireless_ship_key(bool pressed) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    keyrecord_t record = {
        .event.pressed = pressed,
        .event.time = timer_read()
    };

    process_record_wireless(ZSA_SHIP_MODE, &record);
#endif
}

bool is_usb_connected(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return usb_connected_cached;
#else
    // fixed for wired
    return true;
#endif
}

bool is_ble_connected(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return ble_connected_cached;
#else
    // fixed for wired
    return false;
#endif

}

bool is_ble_connecting(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return ble_connecting_cached;
#else
    // fixed for wired
    return false;
#endif
}

uint8_t get_target_ble_bank(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return target_ble_bank_cached;
#else
    // fixed for wired
    return 0;
#endif
}


void keyboard_post_init_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    update_trigger = timer_read_fast() + CONNECT_PROBE_INIT;

    usb_connected_cached = false;
    ble_connected_cached = false;
    ble_connecting_cached = false;
    target_ble_bank_cached = 0;
#endif
}

void housekeeping_task_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    const fast_timer_t now = timer_read_fast();

    if (timer_expired_fast(now, update_trigger) == false) return;
    update_trigger += CONNECT_PROBE_DELAY;

    if (usb_connected_state()) {
        update_trigger += CONNECT_PROBE_DELAY_EXTRA;

        usb_connected_cached = true;
        ble_connected_cached = false;
        ble_connecting_cached = false;
        target_ble_bank_cached = 0;

        return;
    }

    usb_connected_cached = false;
    ble_connected_cached = false;
    ble_connecting_cached = false;

    for (uint8_t bank = 0; bank < ZSA_BLE_BANK_COUNT; bank++) {
        uint8_t state = zsa_wireless_ble_bank_view(bank);

        if (state == ZSA_BLE_BANK_VIEW_CONNECTED) {
            update_trigger += CONNECT_PROBE_DELAY_EXTRA;

            ble_connected_cached = true;
            target_ble_bank_cached = bank;
            return;
        }

        if (state == ZSA_BLE_BANK_VIEW_CONNECTING) {
            ble_connecting_cached = true;
            target_ble_bank_cached = bank;
            return;
        }
    }
#endif
}

bool rgb_matrix_indicators_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    // power management & poweroff
    if (virt_layer_state_is(VIRT_LAYER_Poweroff)) {
        const uint8_t f = rgb_matrix_get_val();
        const uint8_t h = f >> 1;
        const uint8_t q = h >> 1;
        const uint8_t o = q >> 1;

        rgb_matrix_set_color_all(o, o, 0);
        rgb_matrix_set_color( 5, f, 0, 0);
        rgb_matrix_set_color(23, f, 0, 0);
        rgb_matrix_set_color(26, f, 0, 0);
        rgb_matrix_set_color(44, f, 0, 0);
        
        return false;
    }

    // ref, wireless module status_layer.c
    // void zsa_wireless_status_render(void)
    const bool disp_left = virt_layer_state_is(VIRT_LAYER_Power_Management_L);
    const bool disp_right = virt_layer_state_is(VIRT_LAYER_Power_Management_R);
    const bool disp_or = disp_left || disp_right;

    if (disp_or) {
        const uint8_t f = rgb_matrix_get_val();
        const uint8_t h = f >> 1;
        const uint8_t q = h >> 1;
        //const uint8_t o = q >> 1;

        if (zsa_wireless_battery_fresh()) {
            // battery info OK, clear disp only
            rgb_matrix_set_color_all(0, 0, 0);
        } else {
            // battery info error, disp red and exit
            rgb_matrix_set_color_all(h, 0, 0);
            return false;
        }

        uint8_t left  = zsa_wireless_battery_soc();
        uint8_t right = zsa_wireless_battery_right_soc();
        
        if (left <= 100) {
            if (disp_left) {
                zsa_wireless_status_draw_gauge(44, left);
            }

            if (disp_right) {
                zsa_wireless_status_draw_gauge(6, left);
            }
        }
        /* 0 is unknown here too — see telemetry_battery(). */
        if (right > 0 && right <= 100) {
            if (disp_left) {
                zsa_wireless_status_draw_gauge(32, right);
            }

            if (disp_right) {
                zsa_wireless_status_draw_gauge(18, right);
            }
        }

        // button guide
        if (disp_left) {
            rgb_matrix_set_color( 5, f, 0, 0);
            rgb_matrix_set_color(23, q, 0, 0);
            rgb_matrix_set_color(26, q, 0, 0);
        }

        if (disp_right) {
            rgb_matrix_set_color( 5, q, 0, 0);
            rgb_matrix_set_color(26, f, 0, 0);
            rgb_matrix_set_color(44, q, 0, 0);
        }

        // if disp terminate here
        return false;
    }

    // ble status overlay on normal layer
    if (usb_connected_cached) {
        return true;
    }

    if (ble_connected_cached) {
        return true;
    }

    if (ble_connecting_cached) {
        const uint8_t bank = target_ble_bank_cached;

        rgb_matrix_set_color( 1 + bank, 0, 0, 0);
        rgb_matrix_set_color( 7 + bank, 0, 0, 0);
        rgb_matrix_set_color(13 + bank, 0, 0, 0);
        //rgb_matrix_set_color(19 + bank, 0, 0, 0);
        
        return true;
    }

    // no connect (1 line)
    //rgb_matrix_set_color(18, 0, 0, 0); 
    rgb_matrix_set_color(19, 0, 0, 0);
    rgb_matrix_set_color(20, 0, 0, 0);
    rgb_matrix_set_color(21, 0, 0, 0);
    rgb_matrix_set_color(22, 0, 0, 0);
    rgb_matrix_set_color(23, 0, 0, 0);
#endif
    // reach here noting to do
    return true;
}