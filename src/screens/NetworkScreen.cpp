#include "Screen.h"
#include "FaceCommon.h"
#include <WiFi.h>

namespace screens {

class NetworkScreen final : public Screen
{
public:
  ScreenId id() const override
  {
    return ScreenId::Network;
  }

  void enter(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    cachedSsid_ = "";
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

    const String ssid = WiFi.SSID();
    if (ssid != cachedSsid_)
    {
      cachedSsid_ = ssid;
      draw(ctx);
    }
  }

private:
  void draw(ScreenContext &ctx)
  {
    ctx.tft.fillScreen(GC9A01A_BLACK);
    ctx.tft.setTextColor(0xFFFF);
    ctx.tft.setTextSize(2);
    ctx.tft.setCursor(18, 32);
    ctx.tft.print("NETWORK");

    ctx.tft.setTextSize(1);
    ctx.tft.setCursor(10, 64);
    ctx.tft.print("SSID:");

    ctx.tft.setTextSize(2);
    ctx.tft.setCursor(10, 76);
    if (cachedSsid_.length() > 0)
    {
      ctx.tft.print(cachedSsid_);
    }
    else
    {
      ctx.tft.print("(not connected)");
    }

    ctx.tft.fillRect(20, 110, 88, 6, accentColor_);
  }

  static constexpr uint32_t refreshIntervalMs_ = 1000;
  uint32_t elapsedMs_ = 0;
  String cachedSsid_;
  uint16_t accentColor_ = 0x07FF;
};

Screen &network_screen()
{
  static NetworkScreen screen;
  return screen;
}

} // namespace screens
