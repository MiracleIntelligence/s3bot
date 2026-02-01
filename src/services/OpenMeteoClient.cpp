#include "OpenMeteoClient.h"

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

namespace services {

static bool fetch_current_temperature(float latitude, float longitude, float &outTempC)
{
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  char url[256];
  snprintf(url, sizeof(url),
           "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f&current=temperature_2m&temperature_unit=celsius",
           latitude, longitude);

  if (!http.begin(client, url))
  {
    return false;
  }

  const int httpCode = http.GET();
  if (httpCode <= 0 || httpCode >= 300)
  {
    http.end();
    return false;
  }

  const String payload = http.getString();
  const size_t capacity = payload.length() + 512;
  DynamicJsonDocument doc(capacity);
  const DeserializationError err = deserializeJson(doc, payload);
  http.end();
  if (err)
  {
    return false;
  }

  if (!doc["current"]["temperature_2m"].is<float>() && !doc["current"]["temperature_2m"].is<double>())
  {
    return false;
  }

  outTempC = doc["current"]["temperature_2m"].as<float>();
  return true;
}

static bool fetch_current_aqi(float latitude, float longitude, int &outAqi)
{
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  char url[256];
  snprintf(url, sizeof(url),
           "https://air-quality-api.open-meteo.com/v1/air-quality?latitude=%.4f&longitude=%.4f&current=us_aqi",
           latitude, longitude);

  if (!http.begin(client, url))
  {
    return false;
  }

  const int httpCode = http.GET();
  if (httpCode <= 0 || httpCode >= 300)
  {
    http.end();
    return false;
  }

  const String payload = http.getString();
  const size_t capacity = payload.length() + 512;
  DynamicJsonDocument doc(capacity);
  const DeserializationError err = deserializeJson(doc, payload);
  http.end();
  if (err)
  {
    return false;
  }

  if (!doc["current"]["us_aqi"].is<int>() && !doc["current"]["us_aqi"].is<float>())
  {
    return false;
  }

  outAqi = static_cast<int>(doc["current"]["us_aqi"].as<float>());
  return true;
}

bool fetch_weather(float latitude, float longitude, WeatherData &out)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    out.hasTemperature = false;
    out.hasAqi = false;
    return false;
  }
  out.hasTemperature = fetch_current_temperature(latitude, longitude, out.temperatureC);
  out.hasAqi = fetch_current_aqi(latitude, longitude, out.usAqi);
  return out.hasTemperature || out.hasAqi;
}

} // namespace services
