#pragma once

void press_wireless_ble_menu_key(bool pressed);
void press_wireless_ship_key(bool pressed);

// state accessor
bool is_usb_connected(void);
bool is_ble_connected(void);
bool is_ble_connecting(void);
uint8_t get_target_ble_bank(void);

void keyboard_post_init_wireless_wired_compat(void);
void housekeeping_task_wireless_wired_compat(void);

bool rgb_matrix_indicators_wireless_wired_compat(void);
