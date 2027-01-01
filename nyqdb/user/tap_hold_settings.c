#include QMK_KEYBOARD_H
#include "version.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

// module safe-guard
#ifndef TAPPING_TERM_PER_KEY
#    error "must enable per key tapping term"
#endif

#ifndef FLOW_TAP_TERM
#    error "must enable flow tapping term"
#endif

#include "core_ext/flexible_behavior/flexible_behavior_os_locale.h"
#include "core_ext/layer/virt_layer.h"
//#include "core_ext/pos/get_pos_from_keyrecord.h"

// per-key tapping parameter setting
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  // direct add to here (split func in more complicate)

  // PFON : Pos Func ONly, dummy in A -> no wait
  // only use with KC_A
  if (keycode == PFON(KC_A)) return 0;

  // MCFW : MaCro FirmWare
  // Macro
  if (keycode == MCFW(KC_M)) return 0;

  // Firmware main
  if (keycode == MCFW(KC_F)) return 0;

  // Color Palette main
  if (keycode == MCFW(KC_C)) return 0;

  // Halt (more margin)
  if (keycode == MCFW(KC_H)) return 997;

  // pos base
  //uint8_t pos = get_pos_from_keyrecord(record);

  // battery & powersave
  //if (pos == 5) return 1249;
  //if (pos == 26) return 1249;
  
  // color palatte
  //if (get_highest_virt_layer_cached() == VIRT_LAYER_Color_Palette) return 0;

  // powersave safety margin
  if (virt_layer_state_is(VIRT_LAYER_Power_Management_L)) return 1201;
  if (virt_layer_state_is(VIRT_LAYER_Power_Management_R)) return 1201;

  return TAPPING_TERM;
}

// flow tap target key
bool is_flow_tap_key(uint16_t keycode) {
  if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
    return false; // Disable Flow Tap on hotkeys.
  }
  switch (get_tap_keycode(keycode)) {
    case KC_SPC:
    case KC_A ... KC_Z:
    case KC_DOT:
    case KC_COMM:
    case KC_SCLN:
    case KC_SLSH:
      return true;
  }
  return false;
}

// tap flow control
// bool is_flow_tap_key(uint16_t keycode) is default
// disable (return 0)
// thumb space LT 
// cursor LT
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record, 
                           uint16_t prev_keycode) {
  if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
    switch (keycode) {
			case PTMH(KC_SPACE):
			
			case PTMH(KC_B):
			case PTMH(KC_V):
		
			case ENSN(KC_L): 
			case ENSN(KC_R):
		
			case PTMH(KC_F11):
			case PTMH(KC_F12):
        return 0;

      default:
        return FLOW_TAP_TERM;  // Longer timeout otherwise.
    }
  }
  
  return 0;  // Disable Flow Tap.
}
