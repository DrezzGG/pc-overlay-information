LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc

ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_MODULE := PCOverlayInformation
    LOCAL_CXXFLAGS += -mfloat-abi=softfp
else
    LOCAL_MODULE := PCOverlayInformation64
endif

LOCAL_SRC_FILES := \
    src/main.cpp \
    src/panels/InfoText.cpp \
    external/aml/mod/logger.cpp

ifeq ($(PC_OVERLAY_VARIANT),selector)
    LOCAL_SRC_FILES += src/panels/SelectorMenu.cpp
    LOCAL_CXXFLAGS += -DPC_OVERLAY_ENABLE_SELECTOR=1
else ifeq ($(PC_OVERLAY_VARIANT),race)
    LOCAL_SRC_FILES += src/panels/RaceHud.cpp
    LOCAL_CXXFLAGS += -DPC_OVERLAY_ENABLE_RACE=1
endif

LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml
LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml-psdk

LOCAL_CXXFLAGS += -O2 -DNDEBUG -std=c++17
LOCAL_LDLIBS += -llog

include $(BUILD_SHARED_LIBRARY)
