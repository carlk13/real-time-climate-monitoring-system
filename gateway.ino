#include "NRF52_Radio_library.h"

// Native nRF52 BLE UART UUIDs
#define UART_SERVICE_UUID      0x0001
#define UART_TX_CHARACTERISTIC 0x0003

NRF52_Radio MicrobitRadio = NRF52_Radio();

void setup() {
  Serial.begin(9600);
  
  // 1. Radio Setup
  MicrobitRadio.enable();
  MicrobitRadio.setGroup(10);
  MicrobitRadio.setFrequencyBand(50);

  // 2. Local Setup
  Serial.println("V2 NATIVE GATEWAY STARTING...");
}

void loop() {
  // Check for wireless data from sensor
  FrameBuffer* buffer = MicrobitRadio.recv();

  if (buffer != NULL) {
    String data = "";
    for (uint8_t i = 0; i < buffer->length - 3; i++) {
      data += (char)buffer->payload[i];
    }

    // A. Send to Laptop Serial (via USB)
    Serial.println(data);

    delay(20);

    // B. Send acknowledgment back to sensor
    sendAck();

    delete buffer;
  }
}

void sendAck() {
    FrameBuffer* ack = new FrameBuffer();
    ack->length = 5;
    ack->group = 10;
    ack->payload[0] = 'O';
    ack->payload[1] = 'K';
    MicrobitRadio.send(ack);
    delete ack;
}