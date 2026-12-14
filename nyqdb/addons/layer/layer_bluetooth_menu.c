#include QMK_KEYBOARD_H
#include "version.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

#include "core_ext/layer/virt_layer.h"

#include "layer_bluetooth_menu.h"

#ifdef COMMUNITY_MODULE_WIRELESS_ENABLE
void keyboard_post_init_layer_bluetooth_menu(void) {

}

layer_state_t layer_state_set_layer_bluetooth_menu(layer_state_t state) {
    return state;
}

#else
void keyboard_post_init_layer_bluetooth_menu(void) {

}

layer_state_t layer_state_set_layer_bluetooth_menu(layer_state_t state) {
    return state;
}
#endif