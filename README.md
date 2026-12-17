# Robo-Keychain

A small OLED keychain inspired by Wrench's animated eyes. In idle mode, two crosses blink every two seconds. Shaking the keychain shows two unequal circles. After motion stops, the display shows angry slashes for five seconds and then returns to the crosses.

## Hardware

- Seeed Studio XIAO ESP32-S3
- 0.96-inch SSD1306 OLED, 128 × 64, I²C address `0x3C`
- LIS3DH accelerometer breakout, I²C address `0x18`
- Protected single-cell 3.7 V LiPo battery, 320 mAh, compatible with the board's charge current
- Three-terminal slide switch
- Hookup wire, solder and heat-shrink tubing
- Plastic backing plates, spacers, mounting screws and a key ring or carabiner
- USB-C data cable for programming and charging

## Wiring

| XIAO | OLED | LIS3DH |
| --- | --- | --- |
| `3V3` | `VDD` | `VCC` and `CS` |
| `GND` | `GND` | `GND` and `SDO/SA0` |
| `D4` (GPIO5) | `SDA` | `SDA` |
| `D5` (GPIO6) | `SCL` | `SCL` |

The OLED and accelerometer share the I²C bus. Test them over USB before connecting the battery.

Connect battery negative to `BAT−` and battery positive to `BAT+` through the slide switch. Use the center and one outer switch terminal after confirming the pair with a continuity test. Disconnect USB and the battery while soldering the board-side wiring. Insulate exposed joints and confirm polarity before connecting the battery. To charge through the XIAO USB-C port, put the switch in the ON position. [XIAO pinout and battery documentation](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/#battery-usage)

## Upload

1. Install the Espressif esp32 board package in Arduino IDE.
2. Install **Adafruit SSD1306** and Adafruit LIS3DH in Library Manager. Accept the dependencies, including Adafruit GFX, Adafruit BusIO and Adafruit Unified Sensor.
3. Open [WrenchEyes.ino](WrenchEyes/WrenchEyes.ino), select **XIAO_ESP32S3** and the board's USB port, then upload.

Set Serial Monitor to 115200 baud to see whether the accelerometer starts and how much the acceleration changes. If needed, adjust `shakeThreshold` in the sketch to tune sensitivity.
