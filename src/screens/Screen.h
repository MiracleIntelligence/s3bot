#pragma once

#include <Adafruit_GC9A01A.h>

namespace screens {

enum class ScreenId
{
  Happy,
  Sad,
  Angry,
  Weather,
  Network,
  Distance,
  Ble
};

struct ScreenContext
{
  Adafruit_GC9A01A &tft;
  uint8_t rgbDataPin;
  uint8_t rgbBrightness;
};

class Screen
{
public:
  virtual ~Screen() = default;
  virtual ScreenId id() const = 0;
  virtual void enter(ScreenContext &ctx, uint16_t eyeColor) = 0;
  virtual void setEyeColor(ScreenContext &ctx, uint16_t eyeColor) = 0;
  virtual void update(ScreenContext &ctx, uint32_t elapsedMs) = 0;
};

} // namespace screens
