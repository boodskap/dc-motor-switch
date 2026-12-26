// Runs the real sketch against a pretend starter panel.
#include "dc_motor_switch.ino"

#include <cstdio>
#include <functional>
#include <vector>

uint32_t fakeTicks = 5000;
uint8_t fakeLevel[8] = {};
FakePower fakePower = {1};
FakeAdc fakeAdc;
FakeExpander expanderChip;
FakeSpi SPI;
std::map<uint8_t, int32_t> fakeSettings;

static int bad = 0, done = 0;
#define CHECK(x) (++done, (x) ? 0 : (++bad, printf("FAILED line %d: %s\n", __LINE__, #x)))

// ---------- The panel: a contactor that holds itself, and the DC motor behind it ----------
// `supply` stands for the voltage relay: it cuts the contactor's coil and,
// through relay K4, opens the unit's SUPPLY input `lateMs` after the contactor has opened.
struct Panel {
  bool remote = true, healthy = true, supply = true, welded = false, redButton = false, on = false;
  bool radioBusy = false, wireOff = false, bridgedV = false, sensorOff = false, burnt = false, noBridge = false, receiver = true;
  double amps = 25, drift = 0;  // what the sensor shows too much, in amperes
  bool poleStuck = false;  // the contactor's contact says off, but the current goes on
  double charge = 0;  // of the capacitor behind the permit pin, 0 to 1
  uint8_t lastPermit = 0;
  int starts = 0, lateMs = 0, sinceCut = 0;
  bool wasStart = false;
} p;

// 4 to 20 mA for 0 to 100 A through 100 ohm. The brushes make the current ripple
int16_t fakeSensor() {
  if (p.sensorOff) return 0;
  if (p.noBridge) return fakeAdc.CH[0].CONFIG & 1 ? 5 : 1100;  // in the air, until the chip's own resistor pulls it down
  if (p.burnt) return 4000;  // R3 is open, or 24 V came to B
  const double amps = (p.on || p.poleStuck ? p.amps * (1 + 0.2 * sin(fakeTicks * 0.9)) : 0) + p.drift;
  const double volts = 0.1 * (4 + 16 * amps / 100);
  return int16_t((volts < 0 ? 0 : volts > 2.6 ? 2.6 : volts) * 4096 / 3.6);  // a sensor ends somewhere above 20 mA
}
void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin == D6 && level == LOW) expanderChip.select();
  if (pin == D7 && level != p.lastPermit) {  // only a change brings charge
    p.lastPermit = level;
    if (level) p.charge += (1 - p.charge) * 0.2;
  }
  fakeLevel[pin] = level;
}
// What happens when, in milliseconds from the start
struct Finished {};
struct Step { uint32_t ms; std::function<void()> what; };
std::vector<Step> plan;
size_t nextStep = 0;
uint32_t begunAt = 0;
bool radioPartStuck = false;
void vTaskDelay(uint32_t ticks) {
  if (!radioPartStuck) radioPartRuns();
  for (uint32_t i = 0; i < ticks; i++) {
    fakeTicks++;
    p.charge *= 1 - 1 / 480.0;
    const bool permit = p.charge > 0.4;
    const bool start = expanderChip.reg[0x14 + 1] & 16;
    if (start && !p.wasStart) p.starts++;
    p.wasStart = start;
    const bool path = p.healthy && p.supply && !p.redButton;
    if (p.remote && start && permit && path) p.on = true;
    if ((!path || (p.remote && !permit)) && !p.welded) p.on = false;
    // K4 is fed from behind the overload relay
    p.sinceCut = p.healthy && p.supply ? 0 : p.sinceCut + 1;
    const bool k4 = p.sinceCut <= p.lateMs;
    fakeLevel[D4] = p.radioBusy && fakeTicks % 7 ? LOW : HIGH;
    expanderChip.reg[0x13] = uint8_t(~((p.remote ? 1 : 0) | (p.on ? 2 : 0) | (p.healthy ? 4 : 0) | (k4 ? 8 : 0)));
    // The 24 V wire to the contacts is loose. A bridge at the unit's own terminals, from 24 to V, still reads closed
    if (p.wireOff) expanderChip.reg[0x13] = p.bridgedV ? uint8_t(~8) : 0xFF;
  }
  const uint32_t ms = uint64_t(fakeTicks - begunAt) * 1000 / 1024;
  if (p.receiver && ms % 60000 == 0) reported(true);
  while (nextStep < plan.size() && ms >= plan[nextStep].ms) plan[nextStep++].what();
  if (nextStep == plan.size()) throw Finished();
}

sensorlink::UnitReply ask(uint8_t action) {
  sensorlink::UnitOrder o;
  o.action = action;
  sensorlink::UnitReply r;
  r.result = sensorlink::kOrderRefused;
  r.why = sensorlink::kCannotDoThat;
  obeyOrder(o, r);
  return r;
}
int32_t value(uint8_t code, int32_t none = -999) {
  sensorlink::Report r;
  measure(r, 25);
  return r.values.get(code, none);
}

void play(std::vector<Step> steps) {
  plan = steps;
  nextStep = 0;
  begunAt = fakeTicks;
  control = motor::Control();
  inputs = motor::Inputs();
  contactsLost = true;
  motorNow = 0;
  lastWhy = 0;
  expanderChip = FakeExpander();
  setup();
  try { motorTask(nullptr); } catch (Finished&) {}
}

int main() {
  using namespace sensorlink;
  fakeSettings[kNormalMa] = 25000;

  CHECK(PRODUCT == kDcMotorProduct);

  // A normal run, and what the receiver hears
  play({{0, [] { CHECK(ask(kStart).why == kUnitFault); }},
        {500, [] { CHECK(ask(kStart).why == kResting); CHECK(ask(kStart).waitS >= 59); CHECK(value(kRunning) == 0); CHECK(value(kRemoteAllowed) == 1);
                   CHECK(value(kTripped) == 0); CHECK(value(kSupplyFault) == 0); CHECK(value(kSensorFault) == 0); CHECK(p.starts == 0); }},
        {61000, [] { CHECK(ask(kStart).result == kOrderTaken); CHECK(ask(kStart).why == kAlreadyRunning); }},
        {63000, [] { CHECK(p.on); CHECK(p.starts == 1); CHECK(reportNow()); CHECK(value(kRunning) == 1); CHECK(!reportNow()); CHECK(value(kRefusedWhy) == 0);
                     CHECK(abs(value(kCurrent) - 25000) < 500); CHECK(unitState() == (kStateRunning | kStateRemote)); }},
        {200000, [] { CHECK(value(kRunTime) == 2); CHECK(ask(kStop).result == kOrderTaken); }},
        {201000, [] { CHECK(!p.on); CHECK(value(kRunning) == 0); CHECK(value(kNotObeyed) == 0); CHECK(value(kStarts24h) == 1); }}});

  // The radio keeps the bus busy most of the time: nothing changes for the motor
  p.radioBusy = true;
  play({{61000, [] { ask(kStart); }}, {63000, [] { CHECK(p.on); }}, {120000, [] { CHECK(p.on); ask(kStop); }}, {121000, [] { CHECK(!p.on); }}});
  p.radioBusy = false;

  // Things that stop it. It stays off when they are gone
  for (int k = 0; k < 6; k++)
    play({{61000, [] { ask(kStart); }},
          {63000, [k] { CHECK(p.on);
      if (k == 0) p.healthy = false;
      if (k == 1) p.supply = false;
      if (k == 2) p.redButton = true;
                        if (k == 3) expanderChip.broken = true;
      if (k == 4) p.amps = 10;
      if (k == 5) p.receiver = false; }},
          {k < 4 ? 64500u : k == 4 ? 90000u : 990000u, [k] { CHECK(!p.on); CHECK(!control.permit()); CHECK(p.charge < 0.4); CHECK(value(kSensorFault) == (k == 3)); CHECK(value(kRunningDry) == (k == 4));
                         CHECK(value(kTripped) == (k == 3 ? -999 : k == 0)); p = Panel(); expanderChip.broken = false; }},
          {1100000, [] { CHECK(!p.on); CHECK(!control.permit()); }}});

  // After the red button the page has to wait for somebody at the motor
  play({{61000, [] { ask(kStart); }}, {63000, [] { p.redButton = true; }}, {64000, [] { p.redButton = false; }},
        {130000, [] { CHECK(!p.on); CHECK(ask(kStart).why == kStoppedHere); CHECK(value(kRefusedWhy) == kStoppedHere); p.remote = false; }},
        {132000, [] { p.remote = true; }}, {133000, [] { CHECK(ask(kStart).result == kOrderTaken); }}, {134000, [] { CHECK(p.on); p = Panel(); }}, {134100, [] {}}});

  // The battery is low. The relay cuts the contactor itself. That is not the red button: the motor stays
  // off, but the page may start it when the voltage is back, also when K4 is slow to open
  for (int late : {0, 20, 80}) {
    p.lateMs = late;
    play({{61000, [] { ask(kStart); }}, {63000, [] { CHECK(p.on); p.supply = false; }},
          {66000, [] { CHECK(!p.on); CHECK(value(kSupplyFault) == 1); CHECK(value(kTripped) == 0); CHECK(ask(kStart).why == kNoSupply); }},
          {130000, [] { p.supply = true; }}, {200000, [] { CHECK(!p.on); CHECK(p.starts == 1); CHECK(ask(kStart).result == kOrderTaken); }},
          {202000, [] { CHECK(p.on); p = Panel(); }}, {202100, [] {}}});
  }
  // A trip opens the same input, but is told as a trip only, and somebody has to go there
  play({{61000, [] { ask(kStart); }}, {63000, [] { p.healthy = false; }}, {66000, [] { CHECK(!p.on); CHECK(value(kTripped) == 1); CHECK(value(kSupplyFault) == 0); p.healthy = true; }},
        {130000, [] { CHECK(ask(kStart).why == kStoppedHere); p = Panel(); }}, {130100, [] {}}});
  // A contactor that bounces, or a disturbed reading of up to a tenth of a second, stops nothing
  play({{61000, [] { ask(kStart); }}, {63000, [] { p.on = false; }}, {63080, [] { p.on = true; }}, {70000, [] { CHECK(p.on); CHECK(value(kRunning) == 1); p = Panel(); }}, {70100, [] {}}});
  // The load is gone: a belt, the water, a fuse. 70 % of the usual current goes on, 50 % stops
  for (double amps : {17.5, 12.5})
    play({{61000, [] { ask(kStart); }}, {63000, [amps] { p.amps = amps; }}, {120000, [amps] { CHECK(p.on == (amps > 15)); CHECK(value(kRunningDry) == (amps < 15)); ask(kStop); }}, {121000, [] { p = Panel(); }}});
  // No current at all: brushes worn out, or the sensor the wrong way round
  play({{61000, [] { ask(kStart); }}, {63000, [] { p.amps = 0; }}, {90000, [] { CHECK(!p.on); CHECK(value(kRunningDry) == 1); p = Panel(); }}, {90100, [] {}}});
  // On Local the relay stops the motor without the unit, and the unit raises no alarm
  play({{100, [] { p.remote = false; p.on = true; }}, {5000, [] { p.supply = false; }}, {12000, [] { CHECK(!p.on); CHECK(value(kRunning) == 0); CHECK(value(kNotObeyed) == 0); CHECK(!control.waitsForReset()); p = Panel(); }}, {12100, [] {}}});

  // The 24 V wire to the contacts is loose for a while. That is not somebody who turned the selector
  for (int bridge = 0; bridge < 2; bridge++)
    play({{61000, [] { ask(kStart); }}, {63000, [] { CHECK(p.on); p.redButton = true; }}, {64000, [] { p.redButton = false; }}, {130000, [bridge] { CHECK(ask(kStart).why == kStoppedHere); p.bridgedV = bridge; p.wireOff = true; }},
          {140000, [] { CHECK(value(kNotObeyed) == 0); p.wireOff = false; }}, {142000, [] { CHECK(!p.on); CHECK(ask(kStart).why == kStoppedHere); p.remote = false; }}, {144000, [] { p.remote = true; }},
          {145000, [] { CHECK(ask(kStart).result == kOrderTaken); }}, {147000, [] { CHECK(p.on); p = Panel(); }}, {147100, [] {}}});
  // On Local, with nothing seen of the current: the loose wire must not turn a running motor into "off"
  play({{100, [] { p.remote = false; p.on = true; }}, {30000, [] { CHECK(value(kRunning) == 1); p.sensorOff = true; p.bridgedV = true; p.wireOff = true; }}, {40000, [] { CHECK(p.on); CHECK(value(kRunning) == -999); CHECK(value(kMainsOn) == 1); p.wireOff = false; }},
        {41000, [] { CHECK(value(kRunning) == 1); p = Panel(); }}, {41100, [] {}}});
  // The unit restarts while the contactor is in. It lets go with the permit relay: no false alarm
  p.on = true;
  p.charge = 1;
  play({{20000, [] { CHECK(!p.on); CHECK(value(kNotObeyed) == 0); CHECK(!control.waitsForReset()); }}, {61500, [] { CHECK(ask(kStart).result == kOrderTaken); }}, {63000, [] { CHECK(p.on); p = Panel(); }}, {63100, [] {}}});

  // In Local the motor belongs to the people there
  play({{100, [] { p.remote = false; p.on = true; }}, {90000, [] { CHECK(value(kRunning) == 1); CHECK(value(kNotObeyed) == 0); CHECK(ask(kStart).why == kNotOnRemote); p = Panel(); }}, {90100, [] {}}});

  // A stuck contactor
  play({{61000, [] { ask(kStart); }}, {63000, [] { p.welded = true; ask(kStop); }}, {70000, [] { CHECK(p.on); CHECK(value(kNotObeyed) == 1); CHECK(ask(kStart).why == kStillStopping); p = Panel(); }}, {70100, [] {}}});

  // A sensor that is not connected is a fault, and doesn't stop the motor
  p.sensorOff = true;
  play({{61000, [] { ask(kStart); }}, {90000, [] { CHECK(p.on); CHECK(value(kSensorFault) == 1); CHECK(value(kCurrent) == -999); ask(kStop); p = Panel(); }}, {90600, [] {}}});

  p.noBridge = true;
  play({{5000, [] { CHECK(!control.running()); CHECK(value(kSensorFault) == 1); CHECK(value(kCurrent) == -999); }}, {61000, [] { ask(kStart); }},
        {90000, [] { CHECK(p.on); CHECK(value(kSensorFault) == 1); ask(kStop); p = Panel(); }}, {90600, [] {}}});

  // A start takes far more current than the sensor can show. That is no fault, and is told as a high current
  play({{61000, [] { ask(kStart); p.amps = 250; }}, {70000, [] { CHECK(p.on); CHECK(value(kSensorFault) == 0); CHECK(value(kCurrent) > 100000); ask(kStop); p = Panel(); }}, {70600, [] {}}});
  // The contactor's contact says off, but the current goes on
  play({{61000, [] { ask(kStart); }}, {63000, [] { p.poleStuck = true; ask(kStop); }}, {80000, [] { CHECK(!p.on); CHECK(value(kRunning) == 1); CHECK(value(kNotObeyed) == 1); CHECK(ask(kStart).result == kOrderRefused); p = Panel(); }}, {80100, [] {}}});
  // A sensor that is a little wrong with no current is not taken for a running motor, up or down
  for (double wrong : {3.0, -3.0}) {
    p.drift = wrong;
    play({{30000, [] { CHECK(value(kRunning) == 0); CHECK(value(kNotObeyed) == 0); CHECK(value(kSensorFault) == 0); CHECK(value(kCurrent) >= 0); }}, {61000, [] { CHECK(ask(kStart).result == kOrderTaken); }}, {62000, [] { CHECK(p.on); p = Panel(); }}, {62100, [] {}}});
  }

  // Without its 24 V the unit can't see the contacts, so it doesn't say that the motor is off
  play({{100, [] { p.remote = false; }}, {5000, [] { CHECK(value(kRunning) == 0); fakePower.USBREGSTATUS = 0; }},
        {9000, [] { CHECK(value(kRunning) == -999); CHECK(value(kRemoteAllowed) == -999); CHECK(value(kMainsOn) == 0); fakePower.USBREGSTATUS = 1; p = Panel(); }}, {9100, [] {}}});

  // 24 V on the sensor's wire, or R3 burnt open: no current is told, on or off, and nothing locks. The fault
  // stays when the voltage on the capacitor sinks through values that look right. This has to be the last one: only a new start of the unit ends it
  p.burnt = true;
  play({{30000, [] { CHECK(value(kRunning) == 0); CHECK(value(kNotObeyed) == 0); CHECK(value(kSensorFault) == 1); CHECK(value(kCurrent) == -999); p.burnt = false; p.drift = 40; }},
        {61000, [] { CHECK(value(kSensorFault) == 1); CHECK(value(kRunning) == 0); CHECK(ask(kStart).result == kOrderTaken); }}, {90000, [] { CHECK(p.on); CHECK(value(kSensorFault) == 1); ask(kStop); }}, {91000, [] { CHECK(!p.on); p = Panel(); }}, {91100, [] {}}});

  // How long the motor is still held after the program stops changing the pin
  p.charge = 1;
  int held = 0;
  while (p.charge > 0.4) { p.charge *= 1 - 1 / 480.0; held++; }
  CHECK(held < 1000);

  // The radio part stands still while the motor runs: no stop order would be heard, so the motor stops
  play({{62000, [] { CHECK(ask(kStart).result == kOrderTaken); }}, {67000, [] { CHECK(control.permit()); radioPartStuck = true; }}, {112000, [] { CHECK(control.permit()); }},
        {129000, [] { CHECK(!control.permit()); radioPartStuck = false; p = Panel(); }}, {130000, [] {}}});

  // A weak battery matters only without the 24 V
  fakePower.USBREGSTATUS = 0;
  CHECK(!supplied());
  fakePower.USBREGSTATUS = 1;
  CHECK(supplied());

  printf("%d checks of the sketch, %d failed\n", done, bad);
  return bad != 0;
}
