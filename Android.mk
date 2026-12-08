LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := dcow
LOCAL_SRC_FILES := dirtycow.c dcow.c
LOCAL_CFLAGS := -O2 -pie -fPIE -DANDROID -Wno-error=implicit-function-declaration
include $(BUILD_EXECUTABLE)
