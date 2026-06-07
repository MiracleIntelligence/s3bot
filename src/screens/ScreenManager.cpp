#include "ScreenManager.h"
#include "FaceCommon.h"

namespace screens {

#if !defined(SCREEN_ENABLE_HAPPY) || SCREEN_ENABLE_HAPPY
Screen &happy_screen();
#define SCREEN_ENABLED_HAPPY 1
#else
#define SCREEN_ENABLED_HAPPY 0
#endif

#if !defined(SCREEN_ENABLE_SAD) || SCREEN_ENABLE_SAD
Screen &sad_screen();
#define SCREEN_ENABLED_SAD 1
#else
#define SCREEN_ENABLED_SAD 0
#endif

#if !defined(SCREEN_ENABLE_ANGRY) || SCREEN_ENABLE_ANGRY
Screen &angry_screen();
#define SCREEN_ENABLED_ANGRY 1
#else
#define SCREEN_ENABLED_ANGRY 0
#endif

#if !defined(SCREEN_ENABLE_WEATHER) || SCREEN_ENABLE_WEATHER
Screen &weather_screen();
#define SCREEN_ENABLED_WEATHER 1
#else
#define SCREEN_ENABLED_WEATHER 0
#endif

#if !defined(SCREEN_ENABLE_NETWORK) || SCREEN_ENABLE_NETWORK
Screen &network_screen();
#define SCREEN_ENABLED_NETWORK 1
#else
#define SCREEN_ENABLED_NETWORK 0
#endif

#if !defined(SCREEN_ENABLE_DISTANCE) || SCREEN_ENABLE_DISTANCE
Screen &distance_screen();
#define SCREEN_ENABLED_DISTANCE 1
#else
#define SCREEN_ENABLED_DISTANCE 0
#endif

#if !defined(SCREEN_ENABLE_BLE) || SCREEN_ENABLE_BLE
Screen &ble_screen();
#define SCREEN_ENABLED_BLE 1
#else
#define SCREEN_ENABLED_BLE 0
#endif

#define SCREEN_COUNT \
    (SCREEN_ENABLED_HAPPY + SCREEN_ENABLED_SAD + SCREEN_ENABLED_ANGRY + \
     SCREEN_ENABLED_WEATHER + SCREEN_ENABLED_NETWORK + SCREEN_ENABLED_DISTANCE + SCREEN_ENABLED_BLE)

#if SCREEN_COUNT == 0
#error "At least one screen must be enabled in platformio.ini"
#endif

static ScreenContext *g_ctx = nullptr;
static Screen *g_current = nullptr;
static uint16_t g_eye_color = 0x001F; // default blue
static Preferences *g_prefs = nullptr;
static String g_ble_peer;

static Screen *g_screens[] = {
#if SCREEN_ENABLED_HAPPY
    &happy_screen(),
#endif
#if SCREEN_ENABLED_SAD
    &sad_screen(),
#endif
#if SCREEN_ENABLED_ANGRY
    &angry_screen(),
#endif
#if SCREEN_ENABLED_WEATHER
    &weather_screen(),
#endif
#if SCREEN_ENABLED_NETWORK
    &network_screen(),
#endif
#if SCREEN_ENABLED_DISTANCE
    &distance_screen(),
#endif
#if SCREEN_ENABLED_BLE
    &ble_screen(),
#endif
};

static ScreenId g_order[] = {
#if SCREEN_ENABLED_HAPPY
    ScreenId::Happy,
#endif
#if SCREEN_ENABLED_SAD
    ScreenId::Sad,
#endif
#if SCREEN_ENABLED_ANGRY
    ScreenId::Angry,
#endif
#if SCREEN_ENABLED_WEATHER
    ScreenId::Weather,
#endif
#if SCREEN_ENABLED_NETWORK
    ScreenId::Network,
#endif
#if SCREEN_ENABLED_DISTANCE
    ScreenId::Distance,
#endif
#if SCREEN_ENABLED_BLE
    ScreenId::Ble,
#endif
};

static constexpr size_t kScreenCount = sizeof(g_order) / sizeof(g_order[0]);

static size_t index_for(ScreenId id)
{
  for (size_t i = 0; i < kScreenCount; ++i)
  {
    if (g_order[i] == id)
    {
      return i;
    }
  }
  return 0;
}

static void save_current_index()
{
  if (g_prefs == nullptr || g_current == nullptr)
  {
    return;
  }
  const size_t idx = index_for(g_current->id());
  g_prefs->putUInt("screen_idx", static_cast<uint32_t>(idx));
}

static Screen &screen_for(ScreenId id)
{
  const size_t idx = index_for(id);
  return *g_screens[idx];
}

static uint16_t default_eye_color(ScreenId id)
{
  if (id == ScreenId::Angry)
  {
    return 0xF800; // red
  }
  if (id == ScreenId::Sad)
  {
    return 0x001F; // blue
  }
  if (id == ScreenId::Weather)
  {
    return 0xFFE0; // yellow accent
  }
  if (id == ScreenId::Network)
  {
    return 0x07FF; // cyan accent
  }
  if (id == ScreenId::Distance)
  {
    return 0xF81F; // magenta accent
  }
  if (id == ScreenId::Ble)
  {
    return 0xF81F; // magenta accent
  }
  return 0x07E0; // green
}

static void set_led_for(ScreenId id)
{
  if (g_ctx == nullptr)
  {
    return;
  }

  // Mood LED colors: happy=green, sad=blue, angry=red.
  // Note: this board's RGB order appears swapped (red/green), so map accordingly.
  if (id == ScreenId::Angry)
  {
    neopixelWrite(g_ctx->rgbDataPin, 0, g_ctx->rgbBrightness, 0); // Red (mapped)
  }
  else if (id == ScreenId::Sad)
  {
    neopixelWrite(g_ctx->rgbDataPin, 0, 0, g_ctx->rgbBrightness); // Blue (mapped)
  }
  else if (id == ScreenId::Distance)
  {
    neopixelWrite(g_ctx->rgbDataPin, 0, g_ctx->rgbBrightness, g_ctx->rgbBrightness); // Cyan (mapped)
  }
  else
  {
    neopixelWrite(g_ctx->rgbDataPin, g_ctx->rgbBrightness, 0, 0); // Green (mapped)
  }
}

void init(Adafruit_GC9A01A &tft, uint8_t rgbDataPin, uint8_t rgbBrightness, Preferences &prefs)
{
  static ScreenContext ctx{tft, rgbDataPin, rgbBrightness};
  g_ctx = &ctx;
  g_prefs = &prefs;
  const uint32_t idx = prefs.getUInt("screen_idx", 0);
  const size_t safeIdx = (idx < kScreenCount) ? idx : 0;
  set(g_order[safeIdx]);
}

void set(ScreenId id)
{
  if (g_ctx == nullptr)
  {
    return;
  }

  const size_t idx = index_for(id);
  if (idx >= kScreenCount)
  {
    id = g_order[0];
  }

  g_ctx->tft.fillScreen(GC9A01A_BLACK);
  g_current = &screen_for(id);
  g_eye_color = default_eye_color(id);
  set_led_for(id);
  g_current->enter(*g_ctx, g_eye_color);
  save_current_index();
}

void next()
{
  if (g_current == nullptr)
  {
    set(ScreenId::Happy);
    return;
  }

  const size_t idx = index_for(g_current->id());
  const size_t nextIdx = (idx + 1) % kScreenCount;
  set(g_order[nextIdx]);
}

void prev()
{
  if (g_current == nullptr)
  {
    set(ScreenId::Happy);
    return;
  }

  const size_t idx = index_for(g_current->id());
  const size_t prevIdx = (idx + kScreenCount - 1) % kScreenCount;
  set(g_order[prevIdx]);
}

ScreenId current()
{
  if (g_current == nullptr)
  {
    return ScreenId::Happy;
  }
  return g_current->id();
}

void set_eye_color(uint16_t eyeColor)
{
  if (g_ctx == nullptr || g_current == nullptr)
  {
    return;
  }
  g_eye_color = eyeColor;
  g_current->setEyeColor(*g_ctx, g_eye_color);
}

uint16_t eye_color()
{
  return g_eye_color;
}

void set_ble_peer(const String &name)
{
  g_ble_peer = name;
}

const String &ble_peer()
{
  return g_ble_peer;
}

void update(uint32_t elapsedMs)
{
  if (g_ctx == nullptr || g_current == nullptr)
  {
    return;
  }
  g_current->update(*g_ctx, elapsedMs);
}

} // namespace screens
