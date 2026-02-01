#include "Screen.h"
#include "FaceCommon.h"

namespace screens {

class AngryScreen final : public Screen
{
public:
  ScreenId id() const override
  {
    return ScreenId::Angry;
  }

  void enter(ScreenContext &ctx, uint16_t eyeColor) override
  {
    draw_base(ctx.tft);
    clear_face(ctx.tft);
    draw_eyes(ctx.tft, eyeColor);
    draw_brows_angry(ctx.tft);
    draw_mouth_angry(ctx.tft);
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

Screen &angry_screen()
{
  static AngryScreen screen;
  return screen;
}

} // namespace screens
