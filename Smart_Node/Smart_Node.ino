#include <Wire.h>
#include <Adafruit_TCS34725.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

#define VIB_PIN 5
#define BTN_PIN 4
#define DF_RX 10
#define DF_TX 11

Adafruit_TCS34725 tcs(
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_GAIN_4X
);

SoftwareSerial dfSerial(DF_RX, DF_TX);
DFRobotDFPlayerMini dfplayer;

bool dfplayerOK = false;
bool detectionActive = false;

unsigned long buttonPressStart = 0;
const unsigned long LONG_PRESS_TIME = 1500;

void setup() {
  Serial.begin(9600);
  dfSerial.begin(9600);

  pinMode(VIB_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);

  if (!tcs.begin()) {
    Serial.println("TCS34725 not found");
    while (1);
  }

  if (dfplayer.begin(dfSerial)) {
    dfplayerOK = true;
    dfplayer.volume(30);
    dfplayer.play(1);
  }

  Serial.println("Smart Node Ready");
}

void loop() {
  handleButton();

  if (!detectionActive) return;

  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);

  if (c < 200) return;

  // YELLOW
  if (r > b * 1.5 && g > b * 1.5 &&
      abs((int)r - (int)g) < (r * 0.3)) {
    alert(5, 3);
  }

  // RED
  else if (r > g * 1.5 && r > b * 1.5 && r > 300) {
    alert(4, 2);
  }

  // GREEN
  else if (g > r * 1.5 && g > b * 1.5 && g > 300) {
    alert(3, 4);
  }

  delay(100);
}

void handleButton() {
  bool pressed = digitalRead(BTN_PIN) == LOW;

  if (pressed && buttonPressStart == 0)
    buttonPressStart = millis();

  if (pressed && !detectionActive &&
      millis() - buttonPressStart >= LONG_PRESS_TIME) {
    detectionActive = true;
    vibrate(1);
    Serial.println("Detection ON");
  }

  if (!pressed) {
    buttonPressStart = 0;
    detectionActive = false;
  }
}

void alert(int track, int vibCount) {
  if (dfplayerOK) dfplayer.play(track);
  vibrate(vibCount);
  delay(3000);
}

void vibrate(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(VIB_PIN, HIGH);
    delay(300);
    digitalWrite(VIB_PIN, LOW);
    delay(300);
  }
}
