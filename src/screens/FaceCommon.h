#pragma once

#include <Adafruit_GC9A01A.h>

namespace screens {

static constexpr uint16_t kHeadFill = 0xC618;

void draw_base(Adafruit_GC9A01A &tft);
void clear_face(Adafruit_GC9A01A &tft);
void draw_eyes(Adafruit_GC9A01A &tft, uint16_t eyeColor);

void draw_brows_happy(Adafruit_GC9A01A &tft);
void draw_brows_sad(Adafruit_GC9A01A &tft);
void draw_brows_angry(Adafruit_GC9A01A &tft);

void draw_mouth_happy(Adafruit_GC9A01A &tft);
void draw_mouth_sad(Adafruit_GC9A01A &tft);
void draw_mouth_angry(Adafruit_GC9A01A &tft);

} // namespace screens
