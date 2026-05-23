SKETCH_DIR := TwoMuxMidiController
FQBN := SparkFun:avr:promicro:cpu=16MHzatmega32U4
PORT ?= /dev/cu.usbmodemMIDI1

.PHONY: compile upload clean board-list

compile:
	arduino-cli compile --fqbn "$(FQBN)" "$(SKETCH_DIR)"

upload:
	arduino-cli upload -p "$(PORT)" --fqbn "$(FQBN)" "$(SKETCH_DIR)"

clean:
	rm -rf build

board-list:
	arduino-cli board list
