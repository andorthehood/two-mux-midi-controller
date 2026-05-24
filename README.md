# Two Mux MIDI Controller

USB MIDI controller firmware for a SparkFun Pro Micro reading potentiometers
through two 16-channel analog multiplexers.

## Hardware

- Board: SparkFun Pro Micro, ATmega32U4, 5V/16MHz
- USB mode: class-compliant USB MIDI via `MIDIUSB`
- Mux address bus:
  - `S0` -> `18`
  - `S1` -> `15`
  - `S2` -> `14`
  - `S3` -> `16`
- Mux B signal -> physical `D10`, read as `A10`
- Mux A signal -> physical `D4`, read as `A6`

This particular hardware does not have pulldown resistors on the mux inputs.
Unused mux channels must stay disabled in `kEnabledControls`; otherwise their
floating analog inputs are noisy enough to send random MIDI CC changes.

## Current Mapping

- `B0` -> CC 20
- `B1` -> CC 21
- `B5` -> CC 25
- `B6` -> CC 26
- `B7` -> CC 27

## Build

```sh
make compile
```

## Upload

```sh
make upload
```

The default upload port is `/dev/cu.usbmodemMIDI1`. Override it when needed:

```sh
make upload PORT=/dev/cu.usbmodemXXXX
```
