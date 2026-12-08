LOCAL_PATH := $(call my-dir)

# Сборка dcow
include $(CLEAR_VARS)
LOCAL_MODULE := dcow
LOCAL_SRC_FILES := dirtycow.c dcow.c
LOCAL_CFLAGS := -O2 -static -DANDROID -Wno-error=implicit-function-declaration
LOCAL_LDFLAGS := -static
include $(BUILD_EXECUTABLE)

# Сборка run-as
include $(CLEAR_VARS)
LOCAL_MODULE := run-as
LOCAL_SRC_FILES := run-as.c
LOCAL_CFLAGS := -O2 -static -DANDROID -Wno-error=implicit-function-declaration
LOCAL_LDFLAGS := -static
include $(BUILD_EXECUTABLE)
