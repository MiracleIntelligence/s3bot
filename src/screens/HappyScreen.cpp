#include "Screen.h"
#include "FaceCommon.h"

namespace screens {

class HappyScreen final : public Screen
{
public:
  ScreenId id() const override
  {
    return ScreenId::Happy;
  }

  void enter(ScreenContext &ctx, uint16_t eyeColor) override
  {
    draw_base(ctx.tft);
    clear_face(ctx.tft);
    draw_eyes(ctx.tft, eyeColor);
    draw_brows_happy(ctx.tft);
    draw_mouth_happy(ctx.tft);
  }

  void setEyeColor(ScreenContext &ctx, uint16_t eyeColor) override
  {
    draw_eyes(ctx.tft, eyeColor);
  }

  void update(ScreenContext &ctx, uint32_t elapsedMs) override
  {
    (void)ctx;
    (void)elapsedMs;
  }
};

Screen &happy_screen()
{
  static HappyScreen screen;
  return screen;
}

} // namespace screens
