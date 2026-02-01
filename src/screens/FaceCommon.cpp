#include "FaceCommon.h"

namespace screens {

void draw_base(Adafruit_GC9A01A &tft)
{
  tft.fillScreen(GC9A01A_BLACK);

  // Robot head
  tft.fillRoundRect(14, 10, 100, 86, 10, kHeadFill); // light gray
  tft.drawRoundRect(14, 10, 100, 86, 10, 0x0000);

  // Antenna
  tft.drawLine(64, 6, 64, 12, 0x07E0);
  tft.fillCircle(64, 4, 3, 0x07E0);

  // Cheeks
  tft.fillCircle(26, 56, 4, 0xF800);
  tft.fillCircle(102, 56, 4, 0xF800);

  // Caption
  tft.setTextColor(0x07E0);
  tft.setTextSize(1);
  tft.setCursor(28, 104);
  tft.print("ROBOT FACE");
}

void clear_face(Adafruit_GC9A01A &tft)
{
  tft.fillRect(20, 24, 88, 64, kHeadFill); // inside head area
}

void draw_eyes(Adafruit_GC9A01A &tft, uint16_t eyeColor)
{
  tft.fillRoundRect(28, 30, 28, 22, 5, eyeColor);
  tft.fillRoundRect(72, 30, 28, 22, 5, eyeColor);
  tft.fillCircle(42, 41, 5, 0xFFFF);
  tft.fillCircle(86, 41, 5, 0xFFFF);
  tft.fillCircle(42, 41, 2, 0x0000);
  tft.fillCircle(86, 41, 2, 0x0000);
}

void draw_brows_happy(Adafruit_GC9A01A &tft)
{
  tft.fillRect(30, 28, 24, 4, 0x0000);
  tft.fillRect(76, 28, 24, 4, 0x0000);
}

void draw_brows_sad(Adafruit_GC9A01A &tft)
{
  tft.fillRect(30, 28, 24, 4, 0x0000);
  tft.fillRect(76, 28, 24, 4, 0x0000);
  tft.fillRect(30, 30, 6, 6, 0x0000);
  tft.fillRect(94, 30, 6, 6, 0x0000);
}

void draw_brows_angry(Adafruit_GC9A01A &tft)
{
  tft.fillRect(30, 28, 24, 4, 0x0000);
  tft.fillRect(76, 28, 24, 4, 0x0000);
  tft.fillRect(30, 26, 6, 6, 0x0000);
  tft.fillRect(94, 26, 6, 6, 0x0000);
}

void draw_mouth_happy(Adafruit_GC9A01A &tft)
{
  tft.fillRoundRect(34, 62, 60, 18, 4, 0x39E7);
  tft.fillRect(40, 74, 49, 4, 0x0000); // main smile
  tft.fillRect(40, 70, 6, 6, 0x0000);  // left upturn (above)
  tft.fillRect(82, 70, 6, 6, 0x0000);  // right upturn (above)
}

void draw_mouth_sad(Adafruit_GC9A01A &tft)
{
  tft.fillRoundRect(34, 62, 60, 18, 4, 0x39E7);
  tft.fillRect(40, 70, 49, 4, 0x0000); // flat line
  tft.fillRect(40, 74, 6, 6, 0x0000);  // left downturn (below)
  tft.fillRect(82, 74, 6, 6, 0x0000);  // right downturn (below)
}

void draw_mouth_angry(Adafruit_GC9A01A &tft)
{
  tft.fillRoundRect(34, 62, 60, 18, 4, 0x39E7);
  tft.fillRect(40, 70, 49, 4, 0x0000);
  for (int x = 42; x <= 86; x += 6)
  {
    tft.fillRect(x, 66, 4, 6, 0x0000);
  }
}

} // namespace screens
