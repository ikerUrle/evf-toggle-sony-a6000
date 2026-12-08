LOCAL_PATH := $(call my-dir)
PLATFORMDIR = platform

# Stub of the camera's libosal_uipc.so, only to link against. The real library is already on the camera.
include $(CLEAR_VARS)
LOCAL_MODULE := osal_uipc
LOCAL_SRC_FILES := $(PLATFORMDIR)/stubs/osal_uipc.S
LOCAL_C_INCLUDES := $(LOCAL_PATH)/$(PLATFORMDIR)/stubs
include $(BUILD_SHARED_LIBRARY)

# libevftoggle.so: the toggle, plus the settings-store driver it needs. C only: no C++ runtime, no STL.
include $(CLEAR_VARS)
LOCAL_MODULE := evftoggle
LOCAL_SRC_FILES := jni.c $(PLATFORMDIR)/drivers/backup.c
LOCAL_C_INCLUDES := $(LOCAL_PATH) $(LOCAL_PATH)/$(PLATFORMDIR)
LOCAL_CFLAGS += -Os -Wall -Werror -fvisibility=hidden -ffunction-sections -fdata-sections
LOCAL_CONLYFLAGS += -std=c11
LOCAL_LDFLAGS += -s -Wl,--gc-sections -Wl,--exclude-libs,ALL -Wl,--no-undefined
LOCAL_SHARED_LIBRARIES := osal_uipc
include $(BUILD_SHARED_LIBRARY)
