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

#include "core_ext/wireless_wired_compat/wireless_wired_compat.h"

bool rgb_matrix_indicators_ble_status_overlay(void) {
    if (is_usb_connected()) {
        return true;
    }

    if (is_ble_connected()) {
        return true;
    }

    if (is_ble_connecting()) {
        uint8_t bank = get_target_ble_bank();

        rgb_matrix_set_color( 1 + bank, 0, 0, 0);
        rgb_matrix_set_color( 7 + bank, 0, 0, 0);
        rgb_matrix_set_color(13 + bank, 0, 0, 0);
        //rgb_matrix_set_color(19 + bank, 0, 0, 0);
        
        return true;
    }

    // no connect
    rgb_matrix_set_color(19, 0, 0, 0);
    rgb_matrix_set_color(20, 0, 0, 0);
    rgb_matrix_set_color(21, 0, 0, 0);
    rgb_matrix_set_color(22, 0, 0, 0);
    rgb_matrix_set_color(23, 0, 0, 0);

    //rgb_matrix_set_color(44, 0, 0, 0);
    //rgb_matrix_set_color(45, 0, 0, 0);
    //rgb_matrix_set_color(46, 0, 0, 0);
    //rgb_matrix_set_color(47, 0, 0, 0);
    //rgb_matrix_set_color(48, 0, 0, 0);

    return true;
}