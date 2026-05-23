#include <MIDIUSB.h>

const byte kMuxAddressPins[4] = {
  18, // S0
  15, // S1
  14, // S2
  16  // S3
};

// Physical pins D10 and D4 are analog inputs A10 and A6 on ATmega32U4 boards.
const byte kMuxSignalPins[2] = {
  A10,
  A6
};

const byte kMidiChannel = 1;
const byte kFirstCc = 20;
const byte kMuxCount = 2;
const byte kChannelsPerMux = 16;
const byte kControlCount = kMuxCount * kChannelsPerMux;
const byte kDeadband = 0;
const unsigned long kScanIntervalMs = 10;

// This controller hardware does not have pulldown resistors on the mux inputs.
// Unused channels must stay disabled here, otherwise their floating inputs are
// noisy enough to send random MIDI CC changes.
const bool kEnabledControls[kMuxCount][kChannelsPerMux] = {
  // Mux B on D10/A10. Enable more channels here as you connect pots.
  {true, false, false, false, false, false, true, false,
   false, false, false, false, false, false, false, false},

  // Mux A on D4/A6. Enable more channels here as you connect pots.
  {false, false, false, false, false, false, false, false,
   false, false, false, false, false, false, false, false}
};

byte lastCcValues[kControlCount];
int smoothedValues[kControlCount];
unsigned long lastScanMs = 0;

void setup() {
  for (byte i = 0; i < 4; i++) {
    pinMode(kMuxAddressPins[i], OUTPUT);
    digitalWrite(kMuxAddressPins[i], LOW);
  }

  for (byte i = 0; i < kControlCount; i++) {
    lastCcValues[i] = 255;
    smoothedValues[i] = 0;
  }
}

void loop() {
  if (millis() - lastScanMs < kScanIntervalMs) {
    return;
  }

  lastScanMs = millis();
  bool sentMidi = false;

  for (byte muxChannel = 0; muxChannel < kChannelsPerMux; muxChannel++) {
    selectMuxChannel(muxChannel);
    delayMicroseconds(50);

    for (byte mux = 0; mux < kMuxCount; mux++) {
      if (!kEnabledControls[mux][muxChannel]) {
        continue;
      }

      const byte controlIndex = mux * kChannelsPerMux + muxChannel;
      const int rawValue = analogRead(kMuxSignalPins[mux]);
      smoothedValues[controlIndex] =
          ((smoothedValues[controlIndex] * 7) + rawValue) / 8;
      const byte ccValue = 127 - (smoothedValues[controlIndex] >> 3);

      if (lastCcValues[controlIndex] == 255 ||
          abs((int)ccValue - (int)lastCcValues[controlIndex]) > kDeadband) {
        lastCcValues[controlIndex] = ccValue;
        sendControlChange(kFirstCc + controlIndex, ccValue);
        sentMidi = true;
      }
    }
  }

  if (sentMidi) {
    MidiUSB.flush();
  }
}

void selectMuxChannel(byte channel) {
  for (byte bit = 0; bit < 4; bit++) {
    digitalWrite(kMuxAddressPins[bit], bitRead(channel, bit));
  }
}

void sendControlChange(byte controller, byte value) {
  midiEventPacket_t event = {
    0x0B,
    (byte)(0xB0 | (kMidiChannel - 1)),
    controller,
    value
  };
  MidiUSB.sendMIDI(event);
}
