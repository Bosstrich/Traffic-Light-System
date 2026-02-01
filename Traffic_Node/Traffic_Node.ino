#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Adafruit_NeoPixel.h>

#define NEOPIXEL_PIN 6
#define NUM_PIXELS 12

#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "TL001";

Adafruit_NeoPixel pixels(NUM_PIXELS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

enum LightState { RED, GREEN, YELLOW };
LightState currentState = RED;

void setup() {
  Serial.begin(9600);

  pixels.begin();
  pixels.setBrightness(50);
  pixels.show();

  radio.begin();
  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.println("Traffic Light Node Ready");
}

void loop() {
  // RED
  setColor(255, 0, 0);
  sendState('R');
  delay(5000);

  // GREEN
  setColor(0, 255, 0);
  sendState('G');
  delay(5000);

  // YELLOW
  setColor(255, 255, 0);
  sendState('Y');
  delay(2000);
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NUM_PIXELS; i++) {
    pixels.setPixelColor(i, pixels.Color(r, g, b));
  }
  pixels.show();
}

void sendState(char state) {
  radio.write(&state, sizeof(state));
  Serial.print("Sent state: ");
  Serial.println(state);
}
