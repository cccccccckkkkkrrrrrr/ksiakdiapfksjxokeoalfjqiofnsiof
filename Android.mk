LOCAL_PATH := $(call my-dir)

# Сборка dcow (оставляем статическим)
include $(CLEAR_VARS)
LOCAL_MODULE := dcow
LOCAL_SRC_FILES := dirtycow.c dcow.c
LOCAL_CFLAGS := -O2 -static -DANDROID -Wno-error=implicit-function-declaration
LOCAL_LDFLAGS := -static
include $(BUILD_EXECUTABLE)

# Сборка run-as (динамический, но БЕЗ PIE)
include $(CLEAR_VARS)
LOCAL_MODULE := run-as
LOCAL_SRC_FILES := run-as.c
LOCAL_CFLAGS := -O2 -DANDROID -fno-pie -Wno-error=implicit-function-declaration
LOCAL_LDFLAGS := -no-pie
LOCAL_LDLIBS := -ldl
include $(BUILD_EXECUTABLE)
