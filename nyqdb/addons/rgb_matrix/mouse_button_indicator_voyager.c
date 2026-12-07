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

#include "mouse_button_indicator.h"

bool rgb_matrix_indicators_mouse_button_indicator(void) {
  // if no active nothing to do, pass next
  if ((virt_layer_state_is(VIRT_LAYER_Mouse_L) || virt_layer_state_is(VIRT_LAYER_Mouse_R)) == false) return true;
  
  const uint8_t f = rgb_matrix_get_val();
  const uint8_t h = f >> 1;
  const uint8_t q = h >> 1;
  const uint8_t o = q >> 1;

  if (is_transport_connected() == false) {
    rgb_matrix_set_color_all(o, o, 0);
  } else {
    rgb_matrix_set_color_all(o, o, o);
  }

  if (virt_layer_state_is(VIRT_LAYER_Mouse_L)) {
    // task veiw
    rgb_matrix_set_color(0, 0, 0, f);

    rgb_matrix_set_color(6, f, f, f);
    rgb_matrix_set_color(7, f, f, f);

    rgb_matrix_set_color(36, f, f, f);
    rgb_matrix_set_color(37, f, f, f);
    
    rgb_matrix_set_color(5, 0, f, h);   //4
    rgb_matrix_set_color(11, 0, 0, f);  //3
    rgb_matrix_set_color(17, 0, f, 0);  //2
    rgb_matrix_set_color(25, f, 0, 0);  //1

    rgb_matrix_set_color(26, 0, f, h);  //4
    rgb_matrix_set_color(27, 0, f, 0);  //2
    rgb_matrix_set_color(32, 0, 0, f);  //3

    //rgb_matrix_set_color(33, h, 0, 0);  //1
    //rgb_matrix_set_color(34, h, 0, 0);  //1
    //rgb_matrix_set_color(35, h, 0, 0);  //1
    //rgb_matrix_set_color(36, h, 0, 0);  //1
    rgb_matrix_set_color(38, f, 0, 0);  //1

    if (virt_layer_state_is(VIRT_LAYER_L_thumb_1)) {
      rgb_matrix_set_color(22, f, h, 0);
    }
      
    if (virt_layer_state_is(VIRT_LAYER_R_thumb_1)) {
      rgb_matrix_set_color(45, f, h, 0);
    }

    if (virt_layer_state_is(VIRT_LAYER_L_thumb_2)) {
      rgb_matrix_set_color(24, f, h, 0);
    }
  }

  if (virt_layer_state_is(VIRT_LAYER_Mouse_R)) {
    // task veiw
    rgb_matrix_set_color(0, 0, 0, f);

    rgb_matrix_set_color(6, f, f, f);
    rgb_matrix_set_color(7, f, f, f);

    rgb_matrix_set_color(36, f, f, f);
    rgb_matrix_set_color(37, f, f, f);
    
    rgb_matrix_set_color(26, 0, f, h);  //4
    rgb_matrix_set_color(32, 0, 0, f);  //3
    rgb_matrix_set_color(38, 0, f, 0);  //2
    rgb_matrix_set_color(50, f, 0, 0);  //1

    rgb_matrix_set_color(5, 0, f, h);   //4
    rgb_matrix_set_color(4, 0, f, 0);   //2
    rgb_matrix_set_color(11, 0, 0, f);  //3
    rgb_matrix_set_color(17, f, 0, 0);  //1

    if (virt_layer_state_is(VIRT_LAYER_L_thumb_1)) {
      rgb_matrix_set_color(22, f, h, 0);
    } else {
      rgb_matrix_set_color(22, q, o, 0);
    }

    if (virt_layer_state_is(VIRT_LAYER_R_thumb_1)) {
      rgb_matrix_set_color(45, f, h, 0);
    }

    if (virt_layer_state_is(VIRT_LAYER_L_thumb_2)) {
      rgb_matrix_set_color(24, f, h, 0);
    } 
  }
  
  if (virt_layer_state_is(VIRT_LAYER_Mouse_Upper_L)) {  
    // left side
    rgb_matrix_set_color(5, h, 0, f);   //8
    rgb_matrix_set_color(11, 0, h, f);  //7
    rgb_matrix_set_color(17, f, f, 0);  //6
    rgb_matrix_set_color(23, f, 0, h);  //5
  }

  if (virt_layer_state_is(VIRT_LAYER_L_pinky_1)) {
    rgb_matrix_set_color(7, 0, 0, 0); 
  }

  if (virt_layer_state_is(VIRT_LAYER_L_pinky_2)) {
    rgb_matrix_set_color(6, 0, 0, 0); 
  }

  if (virt_layer_state_is(VIRT_LAYER_Mouse_Upper_R)) {
    // right side
    rgb_matrix_set_color(26, h, 0, f);  //8
    rgb_matrix_set_color(32, 0, h, f);  //7
    rgb_matrix_set_color(38, f, f, 0);  //6
    rgb_matrix_set_color(44, f, 0, h);  //5
  }

  if (virt_layer_state_is(VIRT_LAYER_R_pinky_1)) {
    rgb_matrix_set_color(36, 0, 0, 0); 
  }

  if (virt_layer_state_is(VIRT_LAYER_R_pinky_2)) {
    rgb_matrix_set_color(37, 0, 0, 0); 
  }

  // terminate here, disable overlay
  return false;
}

