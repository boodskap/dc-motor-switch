// The unit's connections to the motor panel: four contacts and the start relay through a port
// expander (MCP23S17), the DC current sensor on D0, and the run permit on D7.
// Expander and Contacts are the same as in the other motor units. CurrentLoop takes the place of their
// Clamp, because a clamp for alternating current sees nothing of a direct current.
//
// Everything here is called from the motor task only. That task has a higher priority than the radio
// code, which uses the same SPI pins. It can interrupt the radio code at any place, so it uses the bus
// only while the radio's chip select is HIGH, and never waits inside a transfer.
#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <math.h>

namespace panel {

constexpr uint8_t PIN_CURRENT = D0, PIN_EXPANDER = D6, PIN_PERMIT = D7;
constexpr uint8_t PIN_RADIO_SELECT = D4;

// Port B of the expander. A closed contact pulls its input LOW.
enum : uint8_t { kRemoteBit = 1, kRunBit = 2, kHealthyBit = 4, kSupplyBit = 8, kStartBit = 16, kLightBit = 32 };

struct Contacts {
  bool known = false;    // the expander answers as it should
  bool remote = false;   // selector on Remote
  bool runs = false;     // the contactor's auxiliary contact
  bool healthy = false;  // overload relay's closed contact: opens when it trips, or when a wire breaks
  bool supply = false;   // voltage relay, or a bridge
};

inline bool transfer(uint8_t* data, size_t size) {
  if (digitalRead(PIN_RADIO_SELECT) == LOW) return false;  // the radio is in the middle of something
  SPI.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));  // the same as RadioLib's
  digitalWrite(PIN_EXPANDER, LOW);
  for (size_t i = 0; i < size; i++) data[i] = SPI.transfer(data[i]);
  digitalWrite(PIN_EXPANDER, HIGH);
  // No endTransaction(): it would switch the bus off, and the radio code may have just switched it on.
  return true;
}

class Expander {
 public:
  // Sets the outputs and reads the contacts. Returns false if the bus was busy: try again soon.
  bool exchange(bool start, bool light, Contacts& now) {
    // Directions, outputs and pull-ups are written each time, so that a disturbed chip recovers.
    uint8_t outputs[] = {0x40, 0x14, 0x01, uint8_t((start ? kStartBit : 0) | (light ? kLightBit : 0))};
    uint8_t directions[] = {0x40, 0x00, 0x02, 0x0F};
    uint8_t pullUps[] = {0x40, 0x0C, 0x02, 0x00};
    uint8_t check[] = {0x41, 0x00, 0, 0};
    uint8_t read[] = {0x41, 0x13, 0};
    if (!transfer(outputs, sizeof(outputs))) return false;
    transfer(directions, sizeof(directions));
    transfer(pullUps, sizeof(pullUps));
    transfer(check, sizeof(check));
    transfer(read, sizeof(read));
    now = Contacts();
    now.known = check[2] == 0x02 && check[3] == 0x0F;
    if (!now.known) return true;
    const uint8_t open = read[2];
    now.remote = !(open & kRemoteBit);
    now.runs = !(open & kRunBit);
    now.healthy = !(open & kHealthyBit);
    now.supply = !(open & kSupplyBit);
    return true;
  }
};

// A bought sensor sends 4 mA for no current and 20 mA for SENSOR_AMPS. On this product's board that
// flows through R3 (100 ohm) to ground: 0.4 V to 2 V at D0. 200 samples, one a millisecond, make one
// result, which smooths out the ripple from the motor's brushes.
class CurrentLoop {
 public:
  void sample() {
    int16_t raw;
    if (!convert(raw)) return;
    sum_ += raw;
    if (++n_ < 200) return;
    loopMa_ = float(sum_) / n_ * (3.6f / 4096) * 1000 / LOOP_OHMS;
    sum_ = 0;
    n_ = 0;
    ready_ = true;
    if (loopMa_ <= kMostMa) tooHigh_ = 0;
    else if (tooHigh_ < 10) tooHigh_++;
    if (tooHigh_ == 10) burnt_ = true;
    lookForMissingBridge();
  }
  bool ready() const { return ready_; }
  // A sensor that works never sends less than 4 mA. Far below that, its supply, a wire or the bridge
  // from A to B is off. A little above 20 mA is believed: a DC motor takes many times its usual current at
  // the start. No working sensor sends more than 30 mA: then its output has a short, or R3 is burnt. After
  // two seconds of that, nothing is believed until the unit starts again.
  bool plausible() const { return ready_ && !burnt_ && opens_ < 3 && loopMa_ >= 3.0f && loopMa_ <= kMostMa; }
  uint32_t milliamps() const {
    const float amps = (loopMa_ - 4) / 16 * SENSOR_AMPS;
    return amps > 0 ? uint32_t(amps * 1000 + 0.5f) : 0;
  }

 private:
  // Without the bridge the input ends in the air and can drift anywhere. So the chip's own weak resistor
  // pulls at it for a moment: R3 holds the voltage, an open input falls to nothing. The current may change
  // meanwhile, so one result is not enough.
  void lookForMissingBridge() {
    int16_t before, after = 0;
    if (!convert(before) || before < kEnoughToTell) return;
    for (int i = 0; i < 8; i++)
      if (!convert(after, true)) return;
    if (after > before / 2) opens_ = 0;
    else if (opens_ < 3) opens_++;
  }

  // Straight to the converter. The battery is read elsewhere with analogRead(), which switches the
  // converter on for each reading, so while it is on this one is left out.
  static bool convert(int16_t& raw, bool pull = false) {
    if (NRF_SAADC->ENABLE) return false;
    static volatile int16_t result;
    NRF_SAADC->RESOLUTION = SAADC_RESOLUTION_VAL_12bit;
    NRF_SAADC->OVERSAMPLE = 0;
    NRF_SAADC->CH[0].PSELN = 0;
    NRF_SAADC->CH[0].PSELP = SAADC_CH_PSELP_PSELP_AnalogInput0;  // D0 is P0.02
    NRF_SAADC->CH[0].CONFIG = (SAADC_CH_CONFIG_GAIN_Gain1_6 << SAADC_CH_CONFIG_GAIN_Pos) |
                              (SAADC_CH_CONFIG_REFSEL_Internal << SAADC_CH_CONFIG_REFSEL_Pos) |
                              ((pull ? SAADC_CH_CONFIG_TACQ_40us : SAADC_CH_CONFIG_TACQ_10us) << SAADC_CH_CONFIG_TACQ_Pos) |
                              ((pull ? SAADC_CH_CONFIG_RESP_Pulldown : SAADC_CH_CONFIG_RESP_Bypass) << SAADC_CH_CONFIG_RESP_Pos);
    NRF_SAADC->RESULT.PTR = reinterpret_cast<uintptr_t>(&result);
    NRF_SAADC->RESULT.MAXCNT = 1;
    NRF_SAADC->ENABLE = 1;
    run(NRF_SAADC->TASKS_START, NRF_SAADC->EVENTS_STARTED);
    const bool good = run(NRF_SAADC->TASKS_SAMPLE, NRF_SAADC->EVENTS_END);
    run(NRF_SAADC->TASKS_STOP, NRF_SAADC->EVENTS_STOPPED);
    NRF_SAADC->ENABLE = 0;
    NRF_SAADC->CH[0].PSELP = 0;
    raw = result;
    return good;
  }
  template <class Task, class Event>
  static bool run(Task& task, Event& event) {
    event = 0;
    task = 1;
    for (int i = 0; i < 2000; i++)
      if (event) {
        event = 0;
        return true;
      }
    return false;
  }

  static constexpr int16_t kEnoughToTell = 300;  // 0.26 V, less than a working sensor gives
  static constexpr float kMostMa = 30;
  bool burnt_ = false;
  int opens_ = 0, n_ = 0, tooHigh_ = 0;
  int64_t sum_ = 0;
  float loopMa_ = 0;
  bool ready_ = false;
};

}  // namespace panel
