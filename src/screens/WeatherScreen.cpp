#include "Screen.h"
#include "FaceCommon.h"
#include "../services/OpenMeteoClient.h"
#include <math.h>

namespace screens {

class WeatherScreen final : public Screen
{
public:
  ScreenId id() const override
  {
    return ScreenId::Weather;
  }

  void enter(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    elapsedSinceFetchMs_ = fetchIntervalMs_;
    draw(ctx);
  }

  void setEyeColor(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    ctx.tft.fillRect(20, 116, 88, 6, accentColor_);
  }

  void update(ScreenContext &ctx, uint32_t elapsedMs) override
  {
    elapsedSinceFetchMs_ += elapsedMs;
    if (elapsedSinceFetchMs_ < fetchIntervalMs_)
    {
      return;
    }

    elapsedSinceFetchMs_ = 0;
    services::WeatherData data{};
    if (services::fetch_weather(kLatitude, kLongitude, data))
    {
      hasTemperature_ = data.hasTemperature;
      hasAqi_ = data.hasAqi;
      temperatureC_ = data.temperatureC;
      usAqi_ = data.usAqi;
      draw(ctx);
    }
  }

private:
  void draw(ScreenContext &ctx)
  {
    ctx.tft.fillScreen(GC9A01A_BLACK);

    // Sun icon (smaller)
    ctx.tft.fillCircle(64, 28, 9, 0xFFE0);
    for (int angle = 0; angle < 360; angle += 45)
    {
      const float rad = angle * 0.0174532925f;
      const int x0 = 64 + static_cast<int>(12 * cos(rad));
      const int y0 = 28 + static_cast<int>(12 * sin(rad));
      const int x1 = 64 + static_cast<int>(16 * cos(rad));
      const int y1 = 28 + static_cast<int>(16 * sin(rad));
      ctx.tft.drawLine(x0, y0, x1, y1, 0xFFE0);
    }

    // Label
    ctx.tft.setTextColor(0xFFFF);
    ctx.tft.setTextSize(2);
    ctx.tft.setCursor(20, 46);
    ctx.tft.print("WEATHER");

    // Data
    ctx.tft.setTextSize(2);
    ctx.tft.setCursor(12, 72);
    if (hasTemperature_)
    {
      ctx.tft.print("TEMP ");
      ctx.tft.print(temperatureC_, 1);
      ctx.tft.print("C");
    }
    else
    {
      ctx.tft.print("TEMP --");
    }

    ctx.tft.setCursor(12, 92);
    if (hasAqi_)
    {
      ctx.tft.print("AQI  ");
      ctx.tft.print(usAqi_);
    }
    else
    {
      ctx.tft.print("AQI  --");
    }

    // Accent bar
    ctx.tft.fillRect(20, 116, 88, 6, accentColor_);
  }

  static constexpr float kLatitude = 50.4547; // Kyiv
  static constexpr float kLongitude = 30.5238; // Kyiv
  static constexpr uint32_t fetchIntervalMs_ = 10UL * 60UL * 1000UL;

  uint32_t elapsedSinceFetchMs_ = fetchIntervalMs_;
  float temperatureC_ = 0.0f;
  int usAqi_ = 0;
  bool hasTemperature_ = false;
  bool hasAqi_ = false;
  uint16_t accentColor_ = 0xFFE0;
};

Screen &weather_screen()
{
  static WeatherScreen screen;
  return screen;
}

} // namespace screens
