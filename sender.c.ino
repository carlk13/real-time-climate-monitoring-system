#include "NRF52_Radio_library.h"
#include <Adafruit_Microbit.h>
#include "DHT.h"

// Hardware Setup
#define DHTPIN 2      
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE);

Adafruit_Microbit microbit;
NRF52_Radio MicrobitRadio = NRF52_Radio();

const int POWER = 7;           
const int GROUP_CODE = 10;     
const int FREQUENCY_BAND = 50; 

FrameBuffer* transmitBuffer;    

// Forward declarations
void transmitData(String message);
String receiveFeedback();

void setup() {
  Serial.begin(9600);

  // Initialize DHT Sensor
  dht.begin();

  // Initialize Microbit Matrix
  microbit.begin();

  // Radio configuration
  MicrobitRadio.setTransmitPower(POWER);
  MicrobitRadio.enable();
  MicrobitRadio.setGroup(GROUP_CODE);
  MicrobitRadio.setFrequencyBand(FREQUENCY_BAND);

  // Initialize buffer
  transmitBuffer = new FrameBuffer();
  
  Serial.println("Sender Station Ready...");   
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
  } else {
    String payload = "T:" + String(t) + " H:" + String(h);

    transmitData(payload);
    unsigned long startWait = millis();
    bool receivedAck = false; 

    while (millis() - startWait < 200) { 
      String ack = receiveFeedback(); 
      if (ack == "OK") { 
        microbit.matrix.print("V"); 
        receivedAck = true; 
        break; 
      }
    }

    if (!receivedAck) {
      microbit.matrix.print("X"); 
    }
  }

  // One Minute Sleep Interval
  // 60 seconds * 1000 milliseconds
  delay(60000); 
}

// Logic to package and send the string
void transmitData(String message) {
  // Truncate to fit buffer limits (max ~32 bytes for radio)
  message = message.substring(0, 28);
  
  transmitBuffer->length = message.length() + 3;
  transmitBuffer->group = GROUP_CODE;
  transmitBuffer->version = 12;
  transmitBuffer->protocol = 14;

  for (uint8_t i = 0; i < message.length(); i++) {
    transmitBuffer->payload[i] = message.charAt(i);
  }

  MicrobitRadio.send(transmitBuffer);
}

// Logic to check if Gateway sent "OK" back
String receiveFeedback() {
  FrameBuffer* receivedPacket = MicrobitRadio.recv();
  String result = "";
  if (receivedPacket != NULL) {
    for (uint8_t i = 0; i < receivedPacket->length - 3; i++) {
      result += (char)receivedPacket->payload[i];
    }
    delete receivedPacket; 
  }
  return result;
}