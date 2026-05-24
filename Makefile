SKETCH := two-mux-midi-controller.ino
FQBN := SparkFun:avr:promicro:cpu=16MHzatmega32U4
PORT ?= /dev/cu.usbmodemMIDI1
DEVICE_NAME ?= Two Mux MIDI Controller
USB_PID ?= 0x9207
BUILD_PROPERTIES := --build-property 'build.usb_product="$(DEVICE_NAME)"' --build-property build.pid=$(USB_PID)
BUILD_DIR := build

.PHONY: compile upload clean board-list

compile:
	arduino-cli compile --clean --fqbn "$(FQBN)" $(BUILD_PROPERTIES) --output-dir "$(BUILD_DIR)" "$(SKETCH)"

upload: compile
	arduino-cli upload -p "$(PORT)" --fqbn "$(FQBN)" --input-dir "$(BUILD_DIR)"

clean:
	rm -rf "$(BUILD_DIR)"

board-list:
	arduino-cli board list
