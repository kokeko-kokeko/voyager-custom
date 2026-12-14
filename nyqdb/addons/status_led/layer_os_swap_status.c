#include QMK_KEYBOARD_H
#include "version.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

#include "core_ext/layer/virt_layer.h"
#include "core_ext/status_led/status_led.h"

#include "layer_os_swap_status.h"

static fast_timer_t status_update_trigger;

static bool status_update_flag;
static bool os_detect_flag;

static bool swap_hands_flag;

void keyboard_post_init_layer_os_swap_status(void) {
  status_update_trigger = timer_read_fast() + 10007;

  status_update_flag = false;
  os_detect_flag = false;
  
  swap_hands_flag = false;
}

layer_state_t layer_state_set_layer_os_swap_status(layer_state_t state) {
  // status LED, if define VOYAGER_USER_LEDS keyboard_config.led_level is not nrl
  // pdate
  //if (is_launching || !keyboard_config.led_level) return state;
  
  uint8_t layer = get_highest_virt_layer(state);

  if(layer < VIRT_LAYER_Flag_END) {
    // update on housekeeping
    //status_led(0b1111, led_pattern_off);

    // state change overwrite status LED, re-calc
    // return to base layer update
    status_update_trigger = timer_read_fast() + 1;
    status_update_flag = true;
    
    return state;
  }

  switch (layer) {
    case VIRT_LAYER_Mouse_L:
    case VIRT_LAYER_Mouse_R:
      // mouse indication
      status_led(0b1100, led_pattern_on);
      status_led(0b0011, led_pattern_off);
      break;
    case VIRT_LAYER_L_thumb_1:
    case VIRT_LAYER_L_thumb_2:
    case VIRT_LAYER_L_thumb_3:
    case VIRT_LAYER_L_thumb_4:
      status_led(0b0010, led_pattern_on);
      status_led(0b1101, led_pattern_off);
      break;
    case VIRT_LAYER_R_thumb_1:
    case VIRT_LAYER_R_thumb_2:
    case VIRT_LAYER_R_thumb_3:
    case VIRT_LAYER_R_thumb_4:
      status_led(0b0001, led_pattern_on);
      status_led(0b1110, led_pattern_off);
      break; 
    case VIRT_LAYER_L_pinky_1:
    case VIRT_LAYER_L_pinky_2:
      status_led(0b1000, led_pattern_on);
      status_led(0b0111, led_pattern_off);
      break;
    case VIRT_LAYER_R_pinky_1:    
    case VIRT_LAYER_R_pinky_2:
      status_led(0b0100, led_pattern_on);
      status_led(0b1011, led_pattern_off);
      break;
    case VIRT_LAYER_Battery_Status_L:    
    case VIRT_LAYER_Battery_Status_R:
      status_led(0b1100, led_pattern_on);
      status_led(0b0011, led_pattern_off);
      break;
    case VIRT_LAYER_Mouse_Upper_L:
    case VIRT_LAYER_Mouse_Upper_R:
      // mouse indication
      status_led(0b1100, led_pattern_on);
      status_led(0b0011, led_pattern_off);
      break; 
    case VIRT_LAYER_L_thumb_1_pinky_1:
    case VIRT_LAYER_L_thumb_1_pinky_2:
      status_led(0b1010, led_pattern_on);
      status_led(0b0101, led_pattern_off);
      break;    
    case VIRT_LAYER_R_thumb_1_pinky_1:
    case VIRT_LAYER_R_thumb_1_pinky_2:
      status_led(0b0101, led_pattern_on);
      status_led(0b1010, led_pattern_off);
      break;
    case VIRT_LAYER_L_thumb_1_R_pinky_1:
    case VIRT_LAYER_L_thumb_1_R_pinky_2:
      status_led(0b0110, led_pattern_on);
      status_led(0b1001, led_pattern_off);
      break;
    case VIRT_LAYER_R_thumb_1_L_pinky_1:
    case VIRT_LAYER_R_thumb_1_L_pinky_2:
      status_led(0b1001, led_pattern_on);
      status_led(0b0110, led_pattern_off);
      break;
    case VIRT_LAYER_LR_thumb_1:
    case VIRT_LAYER_LR_thumb_2:
    case VIRT_LAYER_LR_thumb_3:
    case VIRT_LAYER_LR_thumb_4:
      status_led(0b0011, led_pattern_on);
      status_led(0b1100, led_pattern_off);
      break;
    case VIRT_LAYER_LR_pinky_1:
    case VIRT_LAYER_LR_pinky_2:
      status_led(0b1100, led_pattern_on);
      status_led(0b0011, led_pattern_off);
      break;
    case VIRT_LAYER_Color_Palette:
      status_led(0b1110, led_pattern_on);
      status_led(0b0001, led_pattern_off);
      break;
    case VIRT_LAYER_Firmware:
      status_led(0b1111, led_pattern_on);
      break;
    case VIRT_LAYER_Bluetooth_Menu:
      status_led(0b1100, led_pattern_on);
      status_led(0b0011, led_pattern_off);
      break;
    case VIRT_LAYER_Poweroff:
      status_led(0b1111, led_pattern_off);
      break;

    default:
      status_led(0b1111, led_pattern_off);
      break;
  }

  return state;
}

bool process_detected_host_os_layer_os_swap_status(os_variant_t detected_os) {
  // set flag
  status_update_trigger = timer_read_fast() + 1;
  os_detect_flag = true;
   
  return true;
}

void housekeeping_task_layer_os_swap_status(void) {
  const fast_timer_t now = timer_read_fast();

  // swap check every cycle
  if (is_swap_hands_on() != swap_hands_flag) {
    swap_hands_flag = is_swap_hands_on();
    status_update_flag = true;

    // run next cycle
    status_update_trigger = now + 1;
  }

  // timer early exit
  if (timer_expired_fast(now, status_update_trigger) == false) return;
  // dasable, reset for event happen
  status_update_trigger += (UINT32_MAX / 2) - 1;

  if (os_detect_flag) {
    // reset flag
    os_detect_flag = false;

    // posh off to base
    status_led(0b1111, led_pattern_off);
    
    switch (detected_host_os()) {
      case OS_MACOS:
        status_led(0b1000, led_pattern_oneshot);

        break;
      case OS_IOS:
        status_led(0b0100, led_pattern_oneshot);

        break;
      case OS_WINDOWS:
        status_led(0b0010, led_pattern_oneshot);

        break;
      case OS_LINUX:
        status_led(0b0001, led_pattern_oneshot);

        break;
      case OS_UNSURE:
        status_led(0b1111, led_pattern_oneshot);
        status_led(0b1111, led_pattern_oneshot);
        status_led(0b1111, led_pattern_oneshot);

        // exit here no boot animation
        return;
    }

    // common boot-up animation
    status_led(0b1000, led_pattern_boot0);
    status_led(0b0010, led_pattern_boot1);
    status_led(0b0100, led_pattern_boot2);
    status_led(0b0001, led_pattern_boot3);

    return;
  }
  
  if (status_update_flag) {
    // reset flag
    status_update_flag = false;
    
    if (swap_hands_flag) {
      status_led(0b1100, led_pattern_on);
      return;
    }

    // reach here all off
    status_led(0b1111, led_pattern_off);

    return;
  }
  
  return;
}
