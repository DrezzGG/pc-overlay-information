LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc

ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_MODULE := PCOverlayInformation
    LOCAL_CXXFLAGS += -mfloat-abi=softfp
else
    LOCAL_MODULE := PCOverlayInformation64
endif

# Phase 1 only: the isolated information-text hook.
LOCAL_SRC_FILES := \
    src/main.cpp \
    src/panels/InfoText.cpp \
    external/aml/mod/logger.cpp

LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml
LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml-psdk

LOCAL_CXXFLAGS += -O2 -DNDEBUG -std=c++17
LOCAL_LDLIBS += -llog

include $(BUILD_SHARED_LIBRARY)
