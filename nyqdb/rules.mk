CONSOLE_ENABLE = no
COMMAND_ENABLE = no
ORYX_ENABLE = yes
#RGB_MATRIX_CUSTOM_KB = yes
SPACE_CADET_ENABLE = no


#PRECISION_TRACKPAD_ENABLE = yes
#PRECISION_TRACKPAD_DRIVER = navigator_trackpad

SRC += addons/firmware_map/firmware_map_voyager.c
SRC += addons/layer/layer_bluetooth_menu.c
SRC += addons/layer/layer_caps_word.c
SRC += addons/layer/layer_poweroff.c
SRC += addons/rgb_matrix/ble_status_overlay_voyager.c
SRC += addons/rgb_matrix/color_palette_voyager.c
SRC += addons/rgb_matrix/layer_mod_overlay_voyager.c
SRC += addons/rgb_matrix/mouse_button_indicator_voyager.c
SRC += addons/rgb_matrix/pos_press_overlay_voyager.c
SRC += addons/status_led/layer_os_swap_status.c

SRC += core_ext/debounce/custom_debounce_voyager.c
SRC += core_ext/flexible_behavior/flexible_behavior_os_locale_voyager.c
SRC += core_ext/flexible_behavior/flexible_behavior_os_locale.c
SRC += core_ext/layer/virt_layer.c
SRC += core_ext/pos/get_pos_from_keyrecord_voyager.c
SRC += core_ext/rgb_matrix/fade_matrix.c
SRC += core_ext/status_led/status_led_voyager.c
SRC += core_ext/wireless_wired_compat/wireless_wired_compat_voyager.c

SRC += user/tap_hold_settings.c
SRC += user/user_hooks.c

EXTRAFLAGS += -flto=auto -Os
EXTRAFLAGS += -Werror
EXTRAFLAGS += -march=armv7e-m+fp
EXTRAFLAGS += -mtune=cortex-m4
EXTRAFLAGS += -mcpu=cortex-m4
EXTRAFLAGS += -mfloat-abi=hard
EXTRAFLAGS += -mfpu=fpv4-sp-d16
EXTRAFLAGS += -mthumb 
EXTRAFLAGS += -fsingle-precision-constant 
EXTRAFLAGS += -fstack-protector-strong
EXTRAFLAGS += -fstack-clash-protection

# reduce size
EXTRAFLAGS += -ffunction-sections -fdata-sections
EXTRALDFLAGS += -Wl,--gc-sections,-Map=$(BUILD_DIR)/$(TARGET).map,--cref

