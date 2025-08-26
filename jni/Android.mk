LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
	LOCAL_SRC_FILES:= \
	  ../src/monitor.cpp
	LOCAL_CFLAGS += -fPIE -fexceptions
	LOCAL_LDFLAGS += -fPIE -pie -lz
	LOCAL_LDLIBS := -llog
	LOCAL_MODULE := monitor
	LOCAL_MODULE_TAGS := monitor
include $(BUILD_EXECUTABLE)
	#LOCAL_LDFLAGS := -Wl,--hash-style=sysv
