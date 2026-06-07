#include "Screen.h"
#include "FaceCommon.h"
#include "../services/LoRaDistance.h"

namespace screens {

class DistanceScreen final : public Screen
{
public:
  ScreenId id() const override
  {
    return ScreenId::Distance;
  }

  void enter(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    hasDistance_ = false;
    initialized_ = false;
    elapsedMs_ = refreshIntervalMs_;
    draw(ctx);
  }

  void setEyeColor(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    ctx.tft.fillRect(20, 116, 88, 6, accentColor_);
  }

  void update(ScreenContext &ctx, uint32_t elapsedMs) override
  {
    elapsedMs_ += elapsedMs;
    if (elapsedMs_ < refreshIntervalMs_)
    {
      return;
    }

    elapsedMs_ = 0;
    if (!initialized_)
    {
      initialized_ = services::init_lora();
      draw(ctx);
      return;
    }

    float meters = 0.0f;
    hasDistance_ = services::fetch_distance(meters);
    if (hasDistance_)
    {
      distanceMeters_ = meters;
    }
    draw(ctx);
  }

private:
  void draw(ScreenContext &ctx)
  {
    ctx.tft.fillScreen(GC9A01A_BLACK);
    ctx.tft.setTextColor(0xFFFF);
    ctx.tft.setTextSize(2);
    ctx.tft.setCursor(14, 16);
    ctx.tft.print("DISTANCE");

    ctx.tft.setTextSize(1);
    ctx.tft.setCursor(10, 44);
    if (!services::is_lora_available())
    {
      ctx.tft.print("LoRa module unavailable");
    }
    else if (!initialized_)
    {
      ctx.tft.print("Initializing...");
    }
    else if (!hasDistance_)
    {
      ctx.tft.print("Waiting for range...");
    }
    else
    {
      ctx.tft.print("Slave: ");
      ctx.tft.setCursor(10, 58);
      ctx.tft.setTextSize(3);
      ctx.tft.print(distanceMeters_, 1);
      ctx.tft.print("m");
      ctx.tft.setTextSize(1);
      ctx.tft.setCursor(10, 100);
      ctx.tft.print("Last update");
    }

    ctx.tft.fillRect(20, 116, 88, 6, accentColor_);
  }

  static constexpr uint32_t refreshIntervalMs_ = 2000;
  uint32_t elapsedMs_ = 0;
  float distanceMeters_ = 0.0f;
  bool hasDistance_ = false;
  bool initialized_ = false;
  uint16_t accentColor_ = 0x07FF;
};

Screen &distance_screen()
{
  static DistanceScreen screen;
  return screen;
}

} // namespace screens
