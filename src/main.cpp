#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <SPI.h>
#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEAddress.h>
#include <WiFi.h>
#include <Preferences.h>
#include "screens/ScreenManager.h"

#if __has_include("Secrets.h")
#include "Secrets.h"
#else
static const char *WIFI_SSID = "";
static const char *WIFI_PASSWORD = "";
#endif

// Wemos S3 Mini Pro TFT wiring (GC9107)
// TFT_BL=IO33, TFT_RST=IO34, TFT_CS=IO35, TFT_DC=IO36, MOSI=IO38, MISO=IO39, SCK=IO40
static constexpr int TFT_BL = 33;
static constexpr int TFT_RST = 34;
static constexpr int TFT_CS = 35;
static constexpr int TFT_DC = 36;
static constexpr int TFT_MOSI = 38;
static constexpr int TFT_MISO = 39;
static constexpr int TFT_SCK = 40;

static constexpr int TFT_W = 128;
static constexpr int TFT_H = 128;

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);

// MADCTL bits (for GC9A01A/GC9107)
static constexpr uint8_t MADCTL_BGR = 0x08;

#define RGB_BRIGHTNESS 64 // Change white brightness (max 255)
static constexpr int RGB_POWER = 7;
static constexpr int RGB_DATA = 8;

static constexpr int BTN_HAPPY = 0;
static constexpr int BTN_SAD = 47;
static constexpr int BTN_ANGRY = 48;
// Treat moods as screens; map left/right navigation to two buttons.
static constexpr int BTN_LEFT = BTN_HAPPY;
static constexpr int BTN_RIGHT = BTN_ANGRY;

static constexpr char BLE_DEVICE_NAME[] = "hobot";
static constexpr char BLE_SERVICE_UUID[] = "6e400001-b5a3-f393-e0a9-e50e24dcca9e";
static constexpr char BLE_RX_CHAR_UUID[] = "6e400002-b5a3-f393-e0a9-e50e24dcca9e";
static constexpr char BLE_TX_CHAR_UUID[] = "6e400003-b5a3-f393-e0a9-e50e24dcca9e";

static BLECharacteristic *bleTxChar = nullptr;
static Preferences prefs;
static String wifiSsid;
static String wifiPassword;

static bool apply_color_name(const String &name);
static bool apply_wifi_command(const String &name);

class ServerCallbacks : public BLEServerCallbacks
{
public:
  void onConnect(BLEServer *server, esp_ble_gatts_cb_param_t *param) override
  {
    (void)server;
    if (param != nullptr)
    {
      BLEAddress address(param->connect.remote_bda);
      screens::set_ble_peer(String(address.toString().c_str()));
    }
  }

  void onDisconnect(BLEServer *server, esp_ble_gatts_cb_param_t *param) override
  {
    (void)server;
    (void)param;
    screens::set_ble_peer("");
  }
};

class RxCallbacks : public BLECharacteristicCallbacks
{
public:
  void onWrite(BLECharacteristic *characteristic) override
  {
    if (characteristic == nullptr)
    {
      return;
    }
    const std::string value = characteristic->getValue();
    if (value.empty())
    {
      return;
    }

    const String msg = String(value.c_str());
    bool ok = false;
    if (msg.startsWith("wifi:"))
    {
      ok = apply_wifi_command(msg);
    }
    else
    {
      ok = apply_color_name(msg);
    }
    if (bleTxChar != nullptr)
    {
      if (ok)
      {
        bleTxChar->setValue("ok");
      }
      else
      {
        bleTxChar->setValue("error");
      }
      bleTxChar->notify();
    }

    (void)msg;
  }
};

static bool apply_color_name(const String &name)
{
  String n = name;
  n.trim();
  n.toLowerCase();

  if (n == "red")
  {
    screens::set_eye_color(0xF800);
    return true;
  }
  if (n == "blue")
  {
    screens::set_eye_color(0x001F);
    return true;
  }
  if (n == "yellow")
  {
    screens::set_eye_color(0xFFE0);
    return true;
  }
  if (n == "black" || n == "balack")
  {
    screens::set_eye_color(0x0000);
    return true;
  }
  if (n == "green")
  {
    screens::set_eye_color(0x07E0);
    return true;
  }
  if (n == "white")
  {
    screens::set_eye_color(0xFFFF);
    return true;
  }
  return false;
}

static bool apply_wifi_command(const String &name)
{
  // Format: wifi:ssid;password
  const int prefixLen = 5;
  if (name.length() <= prefixLen)
  {
    return false;
  }

  const int sep = name.indexOf(';', prefixLen);
  if (sep <= prefixLen)
  {
    return false;
  }

  const String ssid = name.substring(prefixLen, sep);
  const String pass = name.substring(sep + 1);
  if (ssid.length() == 0)
  {
    return false;
  }

  wifiSsid = ssid;
  wifiPassword = pass;

  prefs.putString("ssid", wifiSsid);
  prefs.putString("pass", wifiPassword);

  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(wifiSsid.c_str(), wifiPassword.c_str());
  return true;
}

static void setup_ble()
{
  BLEDevice::init(BLE_DEVICE_NAME);
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());
  BLEService *service = server->createService(BLE_SERVICE_UUID);
  bleTxChar = service->createCharacteristic(
      BLE_TX_CHAR_UUID, BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ);
  bleTxChar->addDescriptor(new BLE2902());
  bleTxChar->setValue("BLE ready");

  BLECharacteristic *rxChar = service->createCharacteristic(
      BLE_RX_CHAR_UUID,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rxChar->setCallbacks(new RxCallbacks());

  service->start();
  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(BLE_SERVICE_UUID);
  advertising->setScanResponse(true);
  advertising->setMinPreferred(0x06);
  advertising->setMinPreferred(0x12);
  advertising->start();
}

static void setup_wifi()
{
  prefs.begin("wifi", false);
  wifiSsid = prefs.getString("ssid", "");
  wifiPassword = prefs.getString("pass", "");
  if (wifiSsid.length() == 0 && WIFI_SSID != nullptr && WIFI_SSID[0] != '\0')
  {
    wifiSsid = WIFI_SSID;
    wifiPassword = WIFI_PASSWORD;
  }

  if (wifiSsid.length() == 0)
  {
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(wifiSsid.c_str(), wifiPassword.c_str());

  const uint32_t startMs = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < 10000)
  {
    delay(100);
  }
}

void setup()
{
  // RGB LED power
  pinMode(RGB_POWER, OUTPUT);
  digitalWrite(RGB_POWER, HIGH);

  pinMode(BTN_HAPPY, INPUT_PULLUP);
  pinMode(BTN_SAD, INPUT_PULLUP);
  pinMode(BTN_ANGRY, INPUT_PULLUP);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);
  tft.begin();
  tft.setRotation(0);
  // Fix left-right mirroring: clear MX bit (keep BGR color order)
  uint8_t madctl = MADCTL_BGR;
  tft.sendCommand(GC9A01A_MADCTL, &madctl, 1);
  setup_wifi();
  screens::init(tft, RGB_DATA, RGB_BRIGHTNESS, prefs);
  setup_ble();
}

void loop()
{
  static uint32_t lastBtnMs = 0;
  static uint32_t lastUpdateMs = 0;
  static bool lastLeft = false;
  static bool lastRight = false;
  static bool lastSad = false;
  const uint32_t nowMs = millis();
  if (lastUpdateMs == 0)
  {
    lastUpdateMs = nowMs;
  }
  if (nowMs - lastUpdateMs >= 16)
  {
    const uint32_t elapsed = nowMs - lastUpdateMs;
    lastUpdateMs = nowMs;
    screens::update(elapsed);
  }
  if (nowMs - lastBtnMs >= 30)
  {
    lastBtnMs = nowMs;
    const bool leftPressed = (digitalRead(BTN_LEFT) == LOW);
    const bool rightPressed = (digitalRead(BTN_RIGHT) == LOW);
    const bool sadPressed = (digitalRead(BTN_SAD) == LOW);

    const bool leftEdge = leftPressed && !lastLeft;
    const bool rightEdge = rightPressed && !lastRight;
    const bool sadEdge = sadPressed && !lastSad;

    if (leftEdge)
    {
      screens::prev();
    }
    else if (rightEdge)
    {
      screens::next();
    }
    else if (sadEdge)
    {
      screens::set(screens::ScreenId::Sad);
    }

    lastLeft = leftPressed;
    lastRight = rightPressed;
    lastSad = sadPressed;
  }
}
