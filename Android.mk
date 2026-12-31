LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc

# One plugin module name for both ABIs. The output path differs by ABI,
# but the installed AML mod remains the same PCOverlayInformation plugin.
LOCAL_MODULE := PCOverlayInformation

ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_CXXFLAGS += -mfloat-abi=softfp
endif

# Build the complete feature set into the same shared library.
LOCAL_SRC_FILES := \
    src/main.cpp \
    src/panels/InfoText.cpp \
    src/panels/SelectorMenu.cpp \
    src/panels/RaceHud.cpp \
    external/aml/mod/logger.cpp

LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml
LOCAL_C_INCLUDES += $(LOCAL_PATH)/external/aml-psdk

LOCAL_CXXFLAGS += -O2 -DNDEBUG -std=c++17
LOCAL_CXXFLAGS += -DPC_OVERLAY_ENABLE_SELECTOR=1
LOCAL_CXXFLAGS += -DPC_OVERLAY_ENABLE_RACE=1
LOCAL_LDLIBS += -llog

include $(BUILD_SHARED_LIBRARY)
