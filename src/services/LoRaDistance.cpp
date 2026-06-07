#include "LoRaDistance.h"
#include <Arduino.h>
#include <SPI.h>

#if defined(__has_include)
#  if __has_include(<SX128XLT.h>)
#    include <SX128XLT.h>
#    define HAS_SX128XLT 1
#  endif
#endif

namespace services {

#if HAS_SX128XLT

static SX128XLT lora;
static bool initialized = false;
static bool available = true;

// Pins below are example connections from the SX128x ranging sample.
// Update these values to match your LoRa module wiring and the pins exposed by your Lolin S3 Mini Pro.
// Note: the Mini Pro board does not break out IO10, and IO9 is used for the built-in IR sensor.
// Also avoid reusing IO7 for LoRa BUSY on this board because it is already used for RGB power.
static constexpr int kNssPin = 10;
static constexpr int kResetPin = 9;
static constexpr int kBusyPin = 7;
static constexpr int kDio1Pin = 3;

static constexpr uint32_t kFrequency = 2445000000UL;
static constexpr int32_t kOffset = 0;
static constexpr uint8_t kBandwidth = LORA_BW_0800;
static constexpr uint8_t kSpreadingFactor = LORA_SF8;
static constexpr uint8_t kCodeRate = LORA_CR_4_5;
static constexpr uint16_t kCalibration = 11350;
static constexpr int8_t kTxPower = 10;
static constexpr uint32_t kRangingAddress = 16;
static constexpr uint16_t kTxTimeoutMs = 5000;
static constexpr float kDistanceAdjustment = 1.0f;

bool init_lora()
{
  if (initialized || !available)
  {
    return initialized;
  }

  SPI.begin();
  if (!lora.begin(kNssPin, kResetPin, kBusyPin, kDio1Pin, DEVICE_SX1280))
  {
    available = false;
    return false;
  }

  lora.setupRanging(kFrequency, kOffset, kSpreadingFactor, kBandwidth, kCodeRate, kRangingAddress, RANGING_MASTER);
  lora.setRangingCalibration(kCalibration);
  initialized = true;
  return true;
}

bool is_lora_available()
{
  if (!initialized)
  {
    return init_lora();
  }
  return available;
}

bool fetch_distance(float &meters)
{
  meters = 0.0f;
  if (!init_lora())
  {
    return false;
  }

  lora.transmitRanging(kRangingAddress, kTxTimeoutMs, kTxPower, WAIT_TX);
  const uint16_t irqStatus = lora.readIrqStatus();
  if ((irqStatus & IRQ_RANGING_MASTER_RESULT_VALID) == 0)
  {
    return false;
  }

  int32_t rangeResult = lora.getRangingResultRegValue(RANGING_RESULT_RAW);
  if (rangeResult > 800000)
  {
    rangeResult = 0;
  }

  meters = lora.getRangingDistance(RANGING_RESULT_RAW, rangeResult, kDistanceAdjustment);
  return true;
}

#else

bool init_lora()
{
  return false;
}

bool is_lora_available()
{
  return false;
}

bool fetch_distance(float &meters)
{
  (void)meters;
  return false;
}

#endif

} // namespace services
