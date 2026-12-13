LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE    := MyhudMod
LOCAL_SRC_FILES := main.cpp
LOCAL_CPPFLAGS  := -std=c++17 -O2 -fexceptions
LOCAL_LDLIBS    := -llog -lGLESv2 -landroid
include $(BUILD_SHARED_LIBRARY)
