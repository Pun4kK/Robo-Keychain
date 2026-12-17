#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_LIS3DH.h>
#include <math.h>

constexpr unsigned long sampleMs = 20;
constexpr unsigned long stillMs = 450;
constexpr unsigned long angryMs = 5000;
constexpr float shakeThreshold = 2.8f;  // m/s^2 between consecutive samples

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Adafruit_LIS3DH accelerometer;

enum class Face { Crosses, Blink, Circles, Angry };

bool screenReady = false;
bool sensorReady = false;
bool reacted = false;
unsigned long lastSample = 0;
unsigned long lastShake = 0;
Face displayedFace = Face::Crosses;
bool havePreviousSample = false;
float previousX = 0, previousY = 0, previousZ = 0;
float peakChange = 0;
unsigned long lastReport = 0;

void drawFace(Face face) {
  oled.clearDisplay();

  if (face == Face::Circles) {
    for (int inset = 0; inset < 5; ++inset) {
      oled.drawCircle(33, 32, 23 - inset, SSD1306_WHITE);
      oled.drawCircle(95, 32, 18 - inset, SSD1306_WHITE);
    }
  } else if (face == Face::Angry) {
    for (int offset = -3; offset <= 3; ++offset) {
      oled.drawLine(13, 17 + offset, 53, 43 + offset, SSD1306_WHITE);
      oled.drawLine(74, 43 + offset, 114, 17 + offset, SSD1306_WHITE);
    }
  } else {
    const int centers[] = {33, 95};
    for (int x : centers) {
      if (face == Face::Blink) {
        oled.fillRoundRect(x - 20, 29, 41, 6, 3, SSD1306_WHITE);
      } else {
        for (int offset = -3; offset <= 3; ++offset) {
          oled.drawLine(x - 18, 13 + offset, x + 18, 49 + offset, SSD1306_WHITE);
          oled.drawLine(x - 18, 49 + offset, x + 18, 13 + offset, SSD1306_WHITE);
        }
      }
    }
  }

  oled.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(5, 6);  // SDA = D4, SCL = D5
  screenReady = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false);
  sensorReady = accelerometer.begin(0x18);
  if (sensorReady) {
    accelerometer.setRange(LIS3DH_RANGE_4_G);
    accelerometer.setDataRate(LIS3DH_DATARATE_50_HZ);
  }
  if (screenReady) {
    drawFace(displayedFace);
  }
}

void loop() {
  if (!screenReady) {
    return;
  }

  const unsigned long now = millis();
  if (sensorReady && now - lastSample >= sampleMs) {
    lastSample = now;
    sensors_event_t event;
    accelerometer.getEvent(&event);
    const float x = event.acceleration.x;
    const float y = event.acceleration.y;
    const float z = event.acceleration.z;
    const float dx = x - previousX;
    const float dy = y - previousY;
    const float dz = z - previousZ;
    const float change = havePreviousSample ? sqrtf(dx * dx + dy * dy + dz * dz) : 0;
    previousX = x;
    previousY = y;
    previousZ = z;
    havePreviousSample = true;
    if (change > peakChange) {
      peakChange = change;
    }

    if (change > shakeThreshold) {
      lastShake = now;
      reacted = true;
    }
  }

  if (now - lastReport >= 1000) {
    lastReport = now;
    if (sensorReady) {
      Serial.print("LIS3DH OK | peak change: ");
      Serial.println(peakChange, 2);
      peakChange = 0;
    } else {
      Serial.println("LIS3DH not initialized at 0x18");
    }
  }

  Face nextFace = now % 2000 >= 1880 ? Face::Blink : Face::Crosses;
  if (reacted) {
    const unsigned long elapsed = now - lastShake;
    if (elapsed < stillMs) {
      nextFace = Face::Circles;
    } else if (elapsed < stillMs + angryMs) {
      nextFace = Face::Angry;
    } else {
      reacted = false;
      nextFace = Face::Crosses;
    }
  }

  if (nextFace != displayedFace) {
    displayedFace = nextFace;
    drawFace(displayedFace);
  }
}

