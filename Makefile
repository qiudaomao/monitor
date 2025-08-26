BINARY_NAME = monitor
BINARY_PATH = libs/arm64-v8a/$(BINARY_NAME)
CONFIG_FILE = config.ini
REMOTE_PATH = /data/local/tmp
REMOTE_BINARY = $(REMOTE_PATH)/$(BINARY_NAME)
REMOTE_CONFIG = $(REMOTE_PATH)/$(CONFIG_FILE)

.PHONY: all build push run clean

all: build

build:
	ndk-build

push: build
	adb push $(BINARY_PATH) $(REMOTE_BINARY)
	adb push $(CONFIG_FILE) $(REMOTE_CONFIG)
	adb shell chmod 755 $(REMOTE_BINARY)

run: push
	adb shell "cd $(REMOTE_PATH) && ./$(BINARY_NAME)"

clean:
	ndk-build clean
	rm -rf libs obj

help:
	@echo "Available targets:"
	@echo "  build  - Build the project using ndk-build"
	@echo "  push   - Push binary and config to device"
	@echo "  run    - Push and run the monitor on device"
	@echo "  clean  - Clean build artifacts"
	@echo "  help   - Show this help message"