CONSOLE_ENABLE = no
COMMAND_ENABLE = no
ORYX_ENABLE = yes
RGB_MATRIX_CUSTOM_KB = yes
SPACE_CADET_ENABLE = no


#PRECISION_TRACKPAD_ENABLE = yes
#PRECISION_TRACKPAD_DRIVER = navigator_trackpad

OS_DETECTION_ENABLE = yes




EXTRAFLAGS += -flto=auto -O2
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

