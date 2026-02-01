#include "Screen.h"
#include "FaceCommon.h"
#include "ScreenManager.h"

namespace screens {

class BleScreen final : public Screen
{
public:
  ScreenId id() const override
  {
    return ScreenId::Ble;
  }

  void enter(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    draw(ctx);
  }

  void setEyeColor(ScreenContext &ctx, uint16_t eyeColor) override
  {
    accentColor_ = eyeColor;
    ctx.tft.fillRect(20, 110, 88, 6, accentColor_);
  }

  void update(ScreenContext &ctx, uint32_t elapsedMs) override
  {
    (void)elapsedMs;
    const String &peer = screens::ble_peer();
    if (peer != cachedPeer_)
    {
      cachedPeer_ = peer;
      draw(ctx);
    }
  }

private:
  void draw(ScreenContext &ctx)
  {
    ctx.tft.fillScreen(GC9A01A_BLACK);
    ctx.tft.setTextColor(0xFFFF);
    ctx.tft.setTextSize(2);
    ctx.tft.setCursor(36, 32);
    ctx.tft.print("BLE");

    ctx.tft.setTextSize(1);
    ctx.tft.setCursor(10, 60);
    ctx.tft.print("PEER:");

    ctx.tft.setTextSize(1);
    ctx.tft.setCursor(10, 74);
    if (cachedPeer_.length() > 0)
    {
      ctx.tft.print(cachedPeer_);
    }
    else
    {
      ctx.tft.print("(none)");
    }

    ctx.tft.fillRect(20, 110, 88, 6, accentColor_);
  }

  String cachedPeer_;
  uint16_t accentColor_ = 0x07FF;
};

Screen &ble_screen()
{
  static BleScreen screen;
  return screen;
}

} // namespace screens
