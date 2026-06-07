# s3bot

ESP32 S3 Mini Pro project with a TFT-based screen manager and an SX128x LoRa distance ranging screen.

## Wiring Guide for ESP32 S3 Mini Pro

### 1. TFT Display (Adafruit GC9A01A)

| ESP32 S3 Mini Pro | TFT Signal |
| --- | --- |
| IO35 | TFT_CS |
| IO36 | TFT_DC |
| IO34 | TFT_RST |
| IO40 | TFT_SCK |
| IO38 | TFT_MOSI |
| IO39 | TFT_MISO |
| IO33 | TFT_BL |

### 2. RGB LED

| ESP32 S3 Mini Pro | LED Signal |
| --- | --- |
| IO8 | RGB data |
| IO7 | RGB power enable |

> The code drives the RGB LED with `RGB_DATA = 8` and powers it with `RGB_POWER = 7`.

### 3. Buttons

| ESP32 S3 Mini Pro | Button |
| --- | --- |
| IO0 | Left / previous screen |
| IO47 | Center / Sad screen shortcut |
| IO48 | Right / next screen |

> Buttons use `INPUT_PULLUP`, so wire the other side of each button to GND.

### 4. SX128x LoRa Module (Ranging Master)

The new distance screen uses an SX128x-based module. The existing code uses example wiring from the reference sketch, but your Lolin S3 Mini Pro board does not expose IO10 on the header and IO9 is reserved for the IR sensor.

| ESP32 S3 Mini Pro | SX128x Signal |
| --- | --- |
| (board-specific GPIO) | NSS |
| (board-specific GPIO) | RESET |
| (board-specific GPIO, not IO7) | BUSY |
| (board-specific GPIO) | DIO1 |
| SPI SCK | SCK |
| SPI MOSI | MOSI |
| SPI MISO | MISO |

> Important: `src/services/LoRaDistance.cpp` currently uses placeholder pins from the example sketch. On the Lolin S3 Mini Pro, update `kNssPin`, `kResetPin`, `kBusyPin`, and `kDio1Pin` to actual exposed GPIOs.

> Also note: IO7 is used by this board for RGB power, so do not use IO7 for the LoRa BUSY pin unless you rewire the RGB power path.

### 5. SPI Bus Notes

The project uses the same SPI bus for both the TFT and the SX128x module. The TFT and LoRa module share `SCK`, `MOSI`, and `MISO`, but each device must have a separate chip select / enable line.

- TFT chip select: IO35
- LoRa NSS: IO10

### 6. PlatformIO Dependency

The project already includes the SX128x library dependency in `platformio.ini`:

```ini
lib_deps =
    adafruit/Adafruit GFX Library@^1.12.4
    adafruit/Adafruit GC9A01A@^1.1.0
    bblanchon/ArduinoJson@^7.2.0
    https://github.com/StuartsProjects/SX12XX-LoRa.git
```

### 7. Notes

- If your SX128x module uses different pins, update `src/services/LoRaDistance.cpp` accordingly.
- If the LoRa module is not present, the `Distance` screen will show a module unavailable message.
- The `Distance` screen is enabled by `-D SCREEN_ENABLE_DISTANCE=1` in `platformio.ini`.

## Screen Navigation

- Left button (`IO0`) moves to the previous screen.
- Right button (`IO48`) moves to the next screen.
- Center button (`IO47`) jumps directly to the Sad screen.

## Troubleshooting

- Check the wiring for the SPI bus and chip selects first.
- Ensure `IO7` is not only used for RGB power and LoRa BUSY at the same time if your hardware does not permit it.
- Verify the SX128x module shares the correct `DEVICE_SX1280` type and is powered with a suitable voltage.
