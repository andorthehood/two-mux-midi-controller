SKETCH := two-mux-midi-controller.ino
FQBN := SparkFun:avr:promicro:cpu=16MHzatmega32U4
PORT ?= /dev/cu.usbmodemMIDI1
DEVICE_NAME ?= Two Mux MIDI Controller
BUILD_PROPERTIES := --build-property 'build.usb_product="$(DEVICE_NAME)"'

.PHONY: compile upload clean board-list

compile:
	arduino-cli compile --fqbn "$(FQBN)" $(BUILD_PROPERTIES) "$(SKETCH)"

upload:
	arduino-cli upload -p "$(PORT)" --fqbn "$(FQBN)" $(BUILD_PROPERTIES) "$(SKETCH)"

clean:
	rm -rf build

board-list:
	arduino-cli board list
