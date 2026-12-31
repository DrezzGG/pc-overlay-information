LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc

ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_MODULE := PCOverlayInformation
    LOCAL_CXXFLAGS += -mfloat-abi=softfp
else
    LOCAL_MODULE := PCOverlayInformation64
endif

# Safe bootstrap only. UI hook translation units are intentionally excluded
# until each hook is validated independently in the target game.
LOCAL_SRC_FILES := \
    src/main.cpp \
    external/aml/mod/logger.cpp

LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml
LOCAL_CXXFLAGS += -O2 -DNDEBUG -std=c++17
LOCAL_LDLIBS += -llog

include $(BUILD_SHARED_LIBRARY)
