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

// only wireless side code, wired only basic nothing to do
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
#include "wireless.h"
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
    return false;
#else
    return true;
#endif
}

bool is_ble_connected(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return false;
#else
    // fixed for wired
    return false;
#endif

}

bool is_ble_connecting(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return false;
#else
    // fixed for wired
    return false;
#endif
}

uint8_t get_target_ble_bank(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
    return 0;
#else
    // fixed for wired
    return 0;
#endif
}


void keyboard_post_init_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE

#endif
}

void housekeeping_task_wireless_wired_compat(void) {
#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE

#endif
}