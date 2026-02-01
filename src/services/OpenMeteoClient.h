#pragma once

#include <stdint.h>

namespace services {

struct WeatherData
{
  float temperatureC;
  int usAqi;
  bool hasTemperature;
  bool hasAqi;
};

bool fetch_weather(float latitude, float longitude, WeatherData &out);

} // namespace services
