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

#include "wireless_wired_compat.h"

#define CONNECT_PROBE_INIT 199
#define CONNECT_PROBE_DELAY 499

// only wireless side code, wired only basic nothing to do
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
#include "usb_util.h"
#include "wireless.h"

static fast_timer_t update_trigger;

static bool usb_connected;
static bool ble_connected;
static bool ble_connecting;
static uint8_t target_ble_bank;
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
    return usb_connected;
#else
    // fixed for wired
    return true;
#endif
}

bool is_ble_connected(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return ble_connected;
#else
    // fixed for wired
    return false;
#endif

}

bool is_ble_connecting(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return ble_connecting;
#else
    // fixed for wired
    return false;
#endif
}

uint8_t get_target_ble_bank(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return target_ble_bank;
#else
    // fixed for wired
    return 0;
#endif
}


void keyboard_post_init_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    update_trigger = timer_read_fast() + CONNECT_PROBE_INIT;

    usb_connected = false;
    ble_connected = false;
    ble_connecting = false;
    target_ble_bank = 0;
#endif
}

void housekeeping_task_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    const fast_timer_t now = timer_read_fast();

    if (timer_expired_fast(now, update_trigger) == false) return;
    update_trigger += CONNECT_PROBE_DELAY;

    if (usb_connected_state()) {
        usb_connected = true;
        ble_connected = false;
        ble_connecting = false;
        target_ble_bank = 0;

        return;
    }

    usb_connected = false;
    ble_connected = false;
    ble_connecting = false;

    for (uint8_t bank = 0; bank < ZSA_BLE_BANK_COUNT; bank++) {
        uint8_t state = zsa_wireless_ble_bank_view(bank);

        if (state == ZSA_BLE_BANK_VIEW_CONNECTED) {
            ble_connected = true;
            target_ble_bank = bank;
            return;
        }

        if (state == ZSA_BLE_BANK_VIEW_CONNECTING) {
            ble_connecting = true;
            target_ble_bank = bank;
            return;
        }
    }

#endif
}