#pragma once

#include <Arduino.h>
#include "Screen.h"
#include <Adafruit_GC9A01A.h>
#include <Preferences.h>

namespace screens {

void init(Adafruit_GC9A01A &tft, uint8_t rgbDataPin, uint8_t rgbBrightness, Preferences &prefs);

void set(ScreenId id);
void next();
void prev();
ScreenId current();

void set_eye_color(uint16_t eyeColor);
uint16_t eye_color();
void update(uint32_t elapsedMs);
void set_ble_peer(const String &name);
const String &ble_peer();

} // namespace screens
