# DC Motor Switch

Starts and stops a 12, 24 or 48 V DC motor from a web page, by LoRa radio: a battery-powered pump, fan, blower or compressor. This repository has our 24 V control unit, which you can print and build, and the plan of a small motor panel around it, made of bought parts that are rated for direct current. A qualified electrician builds and fits the panel. The motor's current never enters our unit.

![Cutaway of the control unit on a wall above the motor panel, with its battery, control board and cables](docs/images/cutaway.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!CAUTION]
> - **A motor that starts by itself can kill.** Only for motors where nobody can reach a moving part: guards closed, and a sign "This motor can start at any time without warning".
> - **Never for** cranes, hoists, winches, lifts, tail lifts, presses, saws, mixers, conveyors, gates, the drive, steering or brakes of a vehicle or boat, or any machine that people reach into. Not for a boat's bilge pump, and not for fuel.
> - **Never where gas, vapour or dust can explode.** The motor's brushes and the contactor make sparks. **A battery that charges can give off hydrogen**, so the panel and the motor don't go into its box or a closed space with it.
> - **Low voltage is not harmless here.** A battery can drive thousands of amperes through a dropped spanner or a ring, and set cables on fire. It can't be switched off.
> - **A stop by radio is not an emergency stop.** Radio can fail. The red button and the isolator have to work without this unit, and do in the wiring below.
> - **Before anybody touches the motor or what it drives: isolator off, locked, and proved dead.** The selector on Off is not enough. Wait until the motor stands still: while it turns, it makes voltage itself.

## Who it is for

Farms, workshops and off-grid places with a motor on a battery that somebody walks to only to press a button. The plan is meant for motors of up to **40 A on the plate**: about 350 W at 12 V, 750 W at 24 V or 1.5 kW at 48 V.

| Your motor | Does it fit? |
|---|---|
| DC motor with brushes and permanent magnets (most small pumps and fans) | Yes |
| DC motor with a field winding beside the armature (shunt) | Only with an electrician who knows them. The field must have current before the armature and never lose it while the motor runs, or it runs far too fast. Its winding needs a resistor or surge part across it when it is switched off |
| Series motor (starter motors, old traction motors) | **Only if its load can never come off**, so no belt and no pump that can run dry. Without load it speeds up until it flies apart |
| Brushless motor, or any motor with an electronic controller | **No.** The controller's capacitors draw a huge current when the contactor closes and can weld it. Use the controller's own run input. That is for a later product of this family |
| Motor fed straight from solar panels, without a battery | **No.** Panels can be far above 48 V, and their current is too small to blow a fuse, so an arc can burn on |
| Mains motors | [Motor Starter Add-on](https://github.com/boodskap/motor-starter-addon), or the [single-phase pump starter](https://github.com/boodskap/pump-starter-single-phase) |

**Telecom batteries often have their plus earthed ("−48 V").** This plan is for a battery whose **minus** is joined to earth or to the metal frame. For a plus-earthed one, the electrician has to plan it anew. A battery with neither side earthed needs its minus joined to the frame first, or an insulation monitor that switches off at the first fault. Otherwise nobody notices that first fault, and a second one can start the motor past the contactor, where no stop works.

## What it does

- **Starts and stops from the [LoRa Receiver's](https://github.com/boodskap/lora-receiver) web page** on your Wi-Fi, or with a [wireless button](https://github.com/boodskap/motor-button).
- **From anywhere through [Boodskap](https://boodskap.io)**, an IoT platform, if you [switch that on](https://github.com/boodskap/lora-receiver#from-boodskap-from-anywhere) for this motor on the receiver's page. It is off at first. Orders over LoRaWAN are not possible yet.
- **By itself, if you set a [rule](https://github.com/boodskap/lora-receiver#by-a-sensor-such-as-a-pump-by-the-level-in-a-tank)** on the receiver's page. "The page" below always means Boodskap, the button and a rule too.
- **Tells the truth about the motor.** "Running" comes from the contactor's own contact and from the measured direct current, never from the order.
- **Notices a lost load.** A brushed motor's current follows its load, so a dry pump, a torn belt or a blown fuse shows, and the motor is stopped.
- **Fails towards off.** On Remote, the motor can run only while a "permit" relay is held. If the program hangs, the supply goes or a wire to that relay breaks, it lets go.
- **Stays off after a power cut** or a restart, until it gets a new start order. With a rule, that can come by itself. A cut that ends while a heavy fan still turns [can be too short for that](#wiring).
- **Respects the red button.** After somebody pressed it, or the overload relay tripped, the page can't start the motor until somebody has turned the selector at the panel away from Remote and back. The same goes when the motor didn't start or stop as told.
- **Has a Local / Off / Remote selector.** On Local the two buttons work without the unit, and the overload and voltage relays still protect motor and battery.
- **Refuses strangers.** Each unit makes its own secret key. A recorded or delayed start order does nothing.

```mermaid
flowchart LR
  W[Receiver's web page] -- start, stop --> R[LoRa receiver]
  R -- LoRa --> U[Motor control unit, 24 V]
  U -- permit and start relays --> P[Motor panel: DC contactor, overload]
  B[Battery, 12 to 48 V] -- fuse, isolator --> P
  P --> M[DC motor]
  P -- contactor, trip, voltage, current --> U
```

## How it fits together

![Exploded view of the unit with every printed part and board named](docs/images/exploded.png)

The pictures are drawn from the 3D model. The panel stands for what your electrician builds. The board is simplified, and the magnetic contacts, screws and most wires are not drawn. The case is 84 × 121 × 24 mm. Its words stand upright when it hangs with its cables downward.

## Parts and cost

About **₹4,500** for the unit and roughly **₹27,000 to ₹50,000** for the panel, a good part of it for the current sensor, before delivery and work. Prices without "est." were on Indian shops' pages in December 2026. The others are our estimates, and the panel's are rough: ask for quotes. The home receiver is separate and costs about ₹3,100. One receiver serves all your units and sensors.

**The unit**

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Recom R-78HB5.0-0.5L converter, 9 to 72 V in, 5 V out (DigiKey India) | 1,423 |
| MCP23S17-E/SO port expander ([ElectronicsComp](https://www.electronicscomp.com/mcp23s17-e-so-microchip-i-o-expander-16-bit-serial-spi-18-v-55-v-soic-28-pins), ₹177 + GST) | 209 |
| All other small parts of the [parts list](hardware/pcb/fabrication/motor_control_unit_parts_list.csv), with the two screw terminals. **R3 is 100 Ω and R2 stays empty** in this product | 450 (est.) |
| Circuit board, four layers, your share of a small order | 350 (est.) |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, **at most 50.5 mm long with that board**: measure it, and never press a longer one in ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which nobody has made or tested yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Screws: 4 pan head M2 × 5 (board), 4 pan head M2.5 × 10 (cable bars), 3 pan head M2.5 × 8 (pack's cover), 4 countersunk M2.5 × 8 (lid), 4 pan head wall screws 4 mm thick, with plugs | 50 (est.) |
| About 100 g of PETG or ASA filament | 110 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

**In the motor panel, bought and fitted by the electrician**

**Everything that breaks the motor's current must have a rating for direct current at your battery's highest voltage.** Alternating current passes through zero a hundred times a second, and that puts an arc out. Direct current doesn't. A switch rated "250 V, 40 A" for alternating current can burn on 48 V. Charging counts too: a 48 V lead battery is charged at about 58 V, and some chargers go to 60 V or more now and then to even out the cells ("equalising"). Take the highest of these.

| Part | What to ask for | About ₹ |
|---|---|---|
| **F0, main fuse** | DC-rated for the battery's highest voltage. Its **breaking capacity** has to be above what the battery can deliver in a short, which for lithium packs can be several thousand amperes. Size: small enough for the thinnest wire behind it, slow enough for the motor's start. **As close to the battery's plus as possible, within about 20 cm**, because the wire before it is unprotected. **If the battery gives off gas** (all lead batteries can), either a sealed type that is made not to light gas, or just outside the battery's box, with a short wire in double insulation. Fit and pull it only with Q1 off and the charging stopped | 1,000 (est.) |
| **Q1, isolator** | two poles, made to switch **DC under load** at your voltage and current, takes a padlock when off. Choose one with a red handle on yellow and mount it within reach of the motor, because it also stops a motor whose contactor is stuck | 2,500 (est.) |
| **KM, contactor** | see [below](#the-contactor) | 3,000 to 12,000 (est.) |
| Extra auxiliary contact on KM | normally open, rated for 24 V DC at 5 mA, besides the one for holding, which needs a DC-13 rating above the coil's current. Many single-pole contactors have only one such contact. **KM's own contact always goes to M**, and a small DC relay beside the coil does the holding, one without a diode ([see below](#the-contactor)). The other way round, M would show the coil and not a stuck contactor | 300 (est.) |
| Suppressor for KM's coil | **the one that KM's maker sells or has built in**, see [below](#the-contactor) | 200 (est.) |
| F1, overload relay | its maker must allow it for DC. Its scale includes the current on the plate, **manual reset**. Its contact 95-96 needs a **DC-13** rating at your voltage above the current of KM's coil. Schneider, for one, [allows its LRD relays on DC below 300 V](https://www.se.com/ca/en/faqs/FA103541/) with the poles in series | 1,500 (est.) |
| Green and red button | 22 mm: one normally open and one normally closed contact, with a DC-13 rating at your voltage above the current of KM's coil. The same goes for the emergency stop's contact | 200 (est.) |
| S1, selector | 22 mm, three positions that stay, left - 0 - right, with **four** normally open contact blocks: one that closes at the left, three at the right. DC-13 rating as for the buttons. Label it LOCAL, OFF, REMOTE. On many brands three blocks may not fit on one side: a cam switch 1-0-2 made with these four contacts is the other way | 700 to 1,500 (est.) |
| K1, permit relay | 24 V DC coil of at most 40 mA, **two** changeover poles, contacts with a **DC-13** rating at your battery's voltage above the current of KM's coil, with socket. Not the "10 A 250 V AC" on its front. If the relay has a diode or light of its own, its plus (A1) goes to 24 | 500 (est.) |
| K2, start relay | the same, one pole is enough | 500 (est.) |
| K3 "no trip" and K4 "voltage good" | two relays with a coil for your battery's voltage **that stands the charging voltage all the time** (see below), one changeover pole that also switches 24 V DC at 5 mA well (gold-plated or bifurcated contacts), full separation between coil and contacts, and **no diode** in the relay or its socket, see [below](#the-contactor) | 1,200 (est.) |
| KV, voltage relay | for DC at your battery's voltage, contact closed while the voltage is good, with an adjustable delay and a gap between off and on. Its contact needs the same DC-13 rating, or a small quick DC relay without a diode between | 2,500 (est.) |
| **Current sensor** | for **DC** (Hall effect), a ring or a clip-on one, output 4 to 20 mA with **4 mA at no current** (not 12 mA, which is for both directions). An ordinary current clamp sees nothing of a direct current. Range: 2 to 3 times the current on the plate, 5 times at most. As drawn, it is a **two-wire** one that lives from its own loop (NK Technologies lists one: [DLTB-420-24L-U-SP](https://www.testequity.com/product/10286811-DLTB-420-24L-U-SP), 0 to 50 A, clip-on. We have not tried it). Others: [below](#the-current-sensor). Leave the sensor out if you only want on and off | 6,000 to 18,000 (est.) |
| F3, sensor's fuse | **63 mA, fast**, in a fuse terminal, right where the sensor's plus leaves the 24 V | 150 (est.) |
| 24 V converter | **isolated**, DIN rail, 24 V out, at most 1 A. Mean Well DDR-15G-24 (9 to 36 V in) for a 12 or 24 V battery, DDR-15L-24 (18 to 75 V in) for 24 or 48 V. **Also needed with a 24 V battery**, because the battery's own voltage swings too far for the unit | 2,500 (est.) |
| F2 for the control circuit, F4 for the converter | DC-rated, each where its thin wire leaves the thick one. F2 no bigger than K1, K2, S1, F1's contact and the buttons allow, often 2 to 4 A: behind a bigger one, a contact can stay welded after a short. F4 as the converter's maker says | 400 (est.) |
| Panel box, wires, lugs, surge parts | closed box, IP54 or better. Motor wires for F0's amperes, the heat and the length: at 12 V, every 0.1 V lost counts. Crimped lugs, every screw tightened to its maker's torque, because a loose one glows at 40 A | 3,000 (est.) |
| Eight-core cable, 6 to 6.5 mm thick outside, 0.2 mm² or more per core, and two two-core cables: one of the same thickness for the supply, and one of at most 4 mm for the sensor | at most 10 m | 500 (est.) |

**Coils on a battery.** A 48 V battery swings from about 42 V to 58 V, a 12 V one from 10.5 to 14.6 V and lower while the motor starts. Many relay coils end at 110% of their name, which is 53 V. Ask for wide-range coils (such as 0.7 to 1.25 times) for KM, K3 and K4, and for K3 and K4 about their heat when they are on all day.

If a **mains charger** hangs on the battery, it must be a certified one with isolation between mains and battery.

### The contactor

- **Rating:** from the maker's table for **DC motors (DC-3, or DC-5 for series motors)** at your battery's highest voltage. Not the AC-3 number, and not DC-1, which is for heaters. It should also stand breaking the current of a motor that is stuck, which is many times the one on the plate. Ask the maker.
- **Two kinds fit.** A three-pole contactor whose maker gives DC motor ratings with **all three poles in series**, as [Schneider describes for its TeSys D](https://www.se.com/id/en/faqs/FA353576/) and as we drew it. Or a single-pole contactor made for batteries, such as Albright's SW180. Then the wire simply goes through its one pole. Check its voltage against the battery **while it charges**: a 48 V battery reaches about 58 V, and shops list the plain SW180 for 48 V only.
- **Plus and minus on its main contacts matter if they are marked.** Many DC contactors blow the arc out with magnets, in one direction only. Wrong way round, they pull it in.
- **No plain diode across the coil.** It keeps the magnet alive for a while, the contacts open slowly, and the arc burns or welds them. In a [test by Gigavac](https://www.sensata.com/sites/default/files/a/sensata-gigavac-gx-series-contactors-coil-suppression-app-note.pdf), opening took 39 to 44 ms with a diode and 9 to 11 ms without. Use the maker's own suppressor, and none beside one that is built in. K1's contact has to stand the voltage that it lets through.
- **The same goes for K3, K4 and any helper relay on the battery's voltage.** Many small DC relays and sockets have a diode inside. When KV or F1 opens, that diode lies across KM's coil through the closed contacts, and KM opens slowly just when the battery is low or the motor is overloaded. Buy them without a diode. If one needs a suppressor, use a varistor or a two-way surge diode.
- **Coil current:** big ones take several amperes for a moment. If that is more than K1's DC-13 rating, use a small DC contactor between, also without a diode.
- Its coil must fit your battery, as said above, and it needs a normally open contact for holding.

### The current sensor

It sends 4 mA for no current and 20 mA at the end of its range, so a broken wire shows as "less than 4". The motor's **plus** wire goes through it once, after F1, in the direction of its arrow. Its output goes to terminal **B**, a short wire joins **A and B**, and R3 on the board turns the current into a voltage.

- **Two wires:** plus from 24 by F3, output to B. It must work with 20 V, because the loop uses up a little of the 24 V.
- **Three or four wires:** these take up to 100 mA for themselves, which is too much for the unit's terminal 24. Feed plus and minus **straight from the converter**, with a fuse of their own as the sensor's maker says, in a sleeve apart from the wire to P. F3 then goes **into the wire to B**, at the sensor. Its data sheet must allow a load of at least 150 Ω.
- F3 is there because a broken sensor can put the full 24 V on B, which would burn R3. That is also why R3 is a 0.5 W type.
- Some sensors, such as LEM's [DHR 100 C420](https://www.digikey.in/en/products/detail/lem-usa-inc/DHR-100-C420/2039219), take 24 V too, but have three or four wires, and some show a current the same way in both directions.
- Write its range into `SENSOR_AMPS` in [`config.h`](firmware/dc_motor_switch/config.h), also after you change its jumper. The first value is 100. For the 50 A sensor in the parts list, write 50. The unit sees a motor only above 5% of that range, 5 A of 100. **A motor that runs lighter than that isn't seen** if the contact at M fails too.
- The wire to B has a **lead of its own**, apart from the panel cable. A short from P to it could hold K1.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the battery cell and your cables before you print. If yours differ, change `contact_l`, `contact_w` and `cable_d` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). A cable that is too thin for the bar needs a layer of heat-shrink tube.

Use PETG or ASA and 0.2 mm layers. Do not use PLA, because the charger gets warm and the latch bends often. The files already lie the right way up. Nothing needs supports.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | **6** | **50%** |
| `lid.stl` | 1 | 4 | 30% |
| `pack_shell.stl` | 1 | 4 | 30% |
| `pack_cover.stl` | 1 | 4 | 60% |
| `cable_bar.stl` | 2 | 4 | 100% |

[`motor_control_unit_plate.3mf`](hardware/motor_control_unit_plate.3mf) holds the parts together, and [`motor_control_unit.step`](hardware/motor_control_unit.step) is for changing them in a CAD program.

**In a computer simulation** at 40 °C, a case printed like this and held by all four wall screws carried these brief loads:

| Load | How many times over |
|---|---|
| 60 N (6 kg) pull on the panel cable | 3.4 |
| 60 N pull on the supply cable | 4.9 |
| 50 N tug at either cable, away from the wall | 2.1 |
| 20 N pull on the lid | 11 |

These are estimates and not physical tests. The tug away from the wall is the weak one, so clip the cables to the wall close to the case. Print the battery pack first and try its latch, because its release was calculated and not tried.

## Wiring

![Wiring diagram: the 24 V side, the control circuit at the battery's voltage and the motor circuit](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf). Contact numbers are the usual ones. Follow those on your parts.

**Terminal PANEL, 24 V only**

| Terminal | Goes to | Closed or on means |
|---|---|---|
| 24 | **plus:** the A1 side of both coils, one side of the contacts below, and the sensor's plus by F3. Both 24 terminals are the same. **Take it only from here.** The contacts numbered 24 on S1 and K1 carry the battery's voltage | |
| P | coil of K1, A2 side | the motor may run on Remote |
| S | coil of K2, A2 side. A relay or socket with a diode or light works only this way round | start, for under a second |
| R | S1, a contact that closes on Remote | orders are allowed |
| M | contactor KM, free normally open contact | the contactor is in |
| T | K3, normally open contact | overload relay healthy, control voltage there |
| V | K4, normally open contact. **No KV: a bridge to 24, both ends in the unit's own terminal** | the battery's voltage is good |
| A | a short wire to B, always | |
| B | the current sensor's output, 4 to 20 mA, in a lead **of its own**. No sensor: only the wire to A | |

**Motor circuit,** all of it switched in the **plus** wire:

1. Battery plus → F0 → Q1 → KM 1-2 → F1 1-2 → KM 3-4 → F1 3-4 → KM 5-6 → F1 5-6 → through the current sensor → motor plus. With a single-pole contactor, KM comes once, then F1's three poles.
2. Motor minus → Q1's second pole → battery minus.
3. The motor's metal frame goes to the earth or chassis bar by a wire of its own, **as thick as the motor's wires**, because it has to carry enough current to blow F0. The battery's minus is joined to the same bar, **at one place only**, on the battery's side of Q1. Without that joint, a chafed wire blows no fuse.
4. F2 and F4 sit right behind Q1. So Q1 makes everything behind it dead. **Its battery-side terminals and the wires to them stay live:** cover them, and take F0 out before anybody works on them. KV gets its supply from behind F2. **A motor that still turns makes voltage, and can hold KM and the unit through its own wires until it has slowed down.** Wait until it stands still before you switch Q1 on again, or it runs on without a new start.

**Control circuit,** at the battery's voltage. All contacts are in the plus, and all coils end at the minus:

1. F2, then F1's normally closed contact 95-96. K3's coil goes behind it.
2. KV's contact. K4's coil goes behind it.
3. The emergency stop, if there is one, and the red button.
4. Then the path splits. **S1 Local** leads to the green button. **S1 Remote** (23-24) leads through pole 1 of K1 to the same point. KM's holding contact stays across the green button.
5. K2 has a path of its own: **a second Remote contact of S1 (33-34), then pole 2 of K1, then K2,** to KM's coil. Don't save that second contact by joining it to the first one: on Local, current would then run backwards through pole 1.

**The converter's 24 V side stays by itself.** Its minus goes to the unit's SUPPLY − and nowhere else, not to the battery's minus, the chassis or earth. (Only a sensor with a wire for its minus also goes there.) If it were joined, one chafed wire from P to the chassis could hold K1.

### Why it is wired like this

- F1, KV, the emergency stop and the red button cut KM's coil themselves. They work on Local and on Remote, and when our unit is dead.
- All switching is in the plus. Because the battery's minus is on the frame, a plus wire that chafes there should blow a fuse. Switched in the minus, it could start the motor.
- Every contact that the unit reads is closed when things are good, so a broken wire looks like a fault and stops the motor.
- KV lets the page start the motor again when the voltage is back. The red button and a trip don't: somebody has to go there. K4 is how the unit tells the two apart.
- The permit relay is held by two transistors in series. Each needs its input to change 500 times a second, which only a working program does. The relay should let go within about a second of a hang, by calculation.
- A stuck K2 alone can't start the motor, because its path runs through K1 too.
- Our unit's battery feeds only the radio, so that a power cut is reported. It can't hold a relay.

### An emergency stop

The one in the diagram opens KM's coil, like the red button. **If KM is stuck, it does nothing.** If the risk assessment of your machine asks for an emergency stop, the electrician adds a second DC contactor in front of KM that only the emergency stop works, or uses the isolator with its red handle for it.

### The battery behind it

- **A low battery.** KV stops the motor before the battery is ruined, and before KM's coil gets weak. It can't help in the first second: KV has to ignore the dip at the start, and on a weak battery KM can chatter and burn just then. Its limit comes from the battery's maker. The voltage rises again as soon as the motor is off, so set KV's "on" clearly above its "off". Otherwise a rule starts and stops the motor again and again.
- **The start** pulls the voltage down for a moment. KV's delay has to be longer than that. On a weak 12 V battery the voltage can fall below the 9 V that the converter needs. Then the unit loses its 24 V, and the motor stops.
- **A lithium battery's own protection** can switch the whole battery off at the motor's start. Its limit must be above the starting current.
- **The panel takes power day and night.** With K3, K4, KV and the converter we estimate 3 to 6 W: at 12 V that is 6 to 12 Ah a day, which empties a car battery in under two weeks. Use a charger or a solar panel, and switch Q1 off when you leave for long.

## What can still go wrong

| What happens | What the design does |
|---|---|
| The unit loses power, hangs or restarts | K1 lets go and the motor stops. It stays off |
| The receiver or the radio fails | The motor stops after `link_loss_min`, 15 minutes at first |
| The unit's radio part stands still, while the rest works on | No order would get through any more, so K1 lets go within about a minute and the motor stops |
| The wire at P touches the converter's minus | It is like a stuck K1: **a stop by radio does nothing.** At S, it is like a stuck K2. That is why this minus must not be joined to the chassis, or a chafed wire does the same |
| The battery is low | KV stops the motor. The page reports `supply_fault`, and can start it when the voltage is back. **A rule then starts it by itself**. If the voltage falls so fast that KM drops before KV acts, the unit takes it for the red button, and somebody has to turn the selector |
| The pump runs dry, a belt tears, a fuse blows, the brushes are worn out | The current falls. If `normal_ma` is set, the unit stops the motor after 10 seconds and reports `running_dry`. **That locks nothing:** after `rest_s` the page or a rule can start it again, up to `most_starts` times a day. The same goes for a stop by `max_run_min` |
| The motor is stuck | It takes many times its usual current, and F1 has to trip. **The unit doesn't look for too much current.** A stuck permanent magnet motor heats up within seconds, so F1 must be set right |
| Somebody presses the red button and the page says Start | Refused until the selector was turned away from Remote and back. A press while the motor is off can't be seen, unless it is still held when the page says Start: then nothing starts, and the page is locked out too |
| Somebody presses the red button and switches the isolator off within 2 seconds | It looks like a power cut. When the power is back, the motor stays off, but the page, or a rule by itself, can start it. **So lock the isolator, and turn the selector to Off before you go near the motor** |
| Overload relay trips and resets itself | Stays off until the selector was turned away from Remote for a second, **with the overload relay already reset**. Set the overload relay to **manual** reset all the same |
| The 24 V wire to all the panel's contacts is loose | K1 lets go and stays off. What was locked stays locked, because the selector only counts while T and V are closed |
| **Only the wire at R is loose** | K1 lets go too. But the unit takes that for the selector, so after a second it releases a lock. **Have a panel that stops now and then for no reason looked at, with the isolator locked** |
| The sensor or its wire breaks, or the bridge from A to B is missing | `current` is missing, and `sensor_fault` comes if `normal_ma` is set. The motor goes on **without its check for a lost load** |
| The sensor is the wrong way round | It depends on the sensor. It may show no current, and then the unit stops the motor 20 seconds after each start if `normal_ma` is set. It may show less than 4 mA, and then `current` is missing and the motor runs on without the check. Or it doesn't care |
| The sensor shows a current that isn't there | Above 5% of its range, the unit takes it for a stuck contactor: `not_obeyed`, and no start |
| A short puts 24 V on B, or R3 is burnt | F3 should blow. The unit believes nothing above 30 mA and treats the sensor as missing until you press its reset button. Then measure the 100 Ω between B and SUPPLY − again, with all wires out |
| K2 sticks | A stop from the page still works, and `not_obeyed` can't see the fault. **A tap on the red button of less than about 0.2 seconds may not stop the motor at all, and after a longer one it can start again for up to a second,** until K1 lets go. So **hold the button for 2 seconds, and turn the selector to Off**. Test K2 once a year (below) |
| **K1's contact sticks** | **A stop by radio does nothing.** The unit reports `not_obeyed`. The red button, the selector and the isolator still work, but **the green button can start the motor on Remote**. After that the page can't start the motor until the selector was turned. **Don't turn it back to Remote before an electrician has changed K1** |
| **The contactor itself sticks.** With direct current that is the likeliest fault | **Nothing but the isolator stops the motor,** not the red button and not the emergency stop. Fuses and F1 don't switch it off either, except F0 in a short. **Lock the isolator until KM has been changed: with Q1 on, the motor runs at once.** The unit reports `not_obeyed` only after a stop from the page or by itself, with the selector left on Remote. If the motor runs on after the red button or on Off, no alarm comes. If the contact at M opens all the same, the unit knows it only from the sensor |
| **S1's Local contact sticks** | **The page and the selector can't stop the motor**, and the green button starts it in every position. The unit reports `not_obeyed` after a stop from the page, but not when the selector is turned to Off. Only the red button, the emergency stop and the isolator stop it. Test S1 once a year (below) |
| The wire to KM's coil touches a plus wire in the panel | **The motor starts, and only the isolator stops it.** Lock it off until the wire is repaired |
| Another wire behind the red button touches a plus wire | The red button, the emergency stop, F1 and KV may do nothing any more, and in the worst place the selector too. **Lead all wires behind the red button apart from those that carry plus all the time.** The test of the red button when fitting and every year shows it |
| **The green button or KM's holding contact sticks** | **On Local the motor starts by itself:** when the selector gets there, when the red button is let go, and when the power or KV comes back. On Remote it starts only with an order, but there a tap on the red button of less than about 0.2 seconds can let it run on. Test it once a year (below) |
| KM's contact at M sticks, or its wire touches 24 | The page shows `running` = 1 all the time and refuses to start. If it happens during a run, the red button stops the motor, but K1 stays on, nothing is locked, and the green button can start it again. **If `running` stays 1 after a stop, lock the isolator** |
| K3 sticks, or the wire at T touches 24 | F1 still stops the motor. But the page shows `supply_fault` instead of `tripped`, and can start it again after F1 is reset, without a turn of the selector |
| One or two of its three poles stick | The motor stops, because all three are in one line, and **nobody notices, but the contactor is now weaker than its rating.** Test it once a year (below) |
| The wire at M breaks while the motor runs | The unit stops it, and reports `not_obeyed` if the sensor still sees current |
| Somebody turns the selector to Remote while the page has no order | Nothing starts |

## Circuit board

The pictures of the board are [at the top of this page](#dc-motor-switch).

**It is the same board as in the other motor units, with two parts changed: R3 is 100 Ω instead of 470 kΩ, and R2 stays empty.** Use the parts list of this repository, and write "DC" on the finished board. A board made for the other units doesn't measure here, and this one doesn't fit them.

This product needs its circuit board. The permit circuit is too important for a perfboard version, so we don't give one.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/motor_control_unit_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `motor_control_unit.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Changing the board in KiCad 9 |
| [`motor_control_unit_gerbers.zip`](hardware/pcb/fabrication/motor_control_unit_gerbers.zip) | The board maker. Order **4 layers**, 1.6 mm, lead-free finish |
| [`motor_control_unit_parts_list.csv`](hardware/pcb/fabrication/motor_control_unit_parts_list.csv), [`motor_control_unit_placement.csv`](hardware/pcb/fabrication/motor_control_unit_placement.csv) | Having the small parts fitted. Choose the shop's part numbers yourself, and check each part's direction in the maker's preview |
| [`motor_control_unit_schematic.pdf`](hardware/pcb/fabrication/motor_control_unit_schematic.pdf), [`motor_control_unit_assembly_drawing.pdf`](hardware/pcb/fabrication/motor_control_unit_assembly_drawing.pdf) | Building and reviewing. The drawing has every part's name. Some did not fit on the board itself |

**Assembly:**

1. Have the board maker solder the small parts, or do it yourself with the assembly drawing. Then solder the converter, the capacitor (mind its plus), the terminals and the plugs.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with these wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Never plug it straight onto the XIAO here. Fit the antenna.
4. Check with a meter that there are **100 Ω between terminal B and SUPPLY −**, and that BAT+ and GND, 3V3 and GND, 5V and GND, and SUPPLY + and − are not joined.
5. Give it power from USB first, without the lithium cell and with nothing on the terminals. Load the program. Take USB off.
6. Cut all soldered pins under the board to 2 mm or less. Lay the board on the case's four posts and hold it with four **M2 × 5 mm** screws. Longer ones can come through the floor.
7. Check the pack's polarity with a meter, and plug it in.

The computer found no part of the board in the way in the case. The heights of the radio board's socket (8.5 mm) and pins are our estimates, and leave little room under the lid, so measure a kit before you order boards.

The EXTENSION pins are for the later products of this family. Leave them free.

## Loading the firmware

> [!WARNING]
> Never connect the XIAO to a computer while wires are on the terminals SUPPLY or PANEL. For an update of a unit that is fitted, the electrician locks the isolator off, and undoes and insulates them. **Fit the antenna before you power the radio.**

1. In the Arduino IDE's Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Set `SENSOR_AMPS` in `config.h` to the range of your current sensor.
4. Open `firmware/dc_motor_switch`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.
5. Open the Serial Monitor with line ending "New Line" and type `key`. It shows the unit's number and its own secret key. Write both down and keep the key to yourself: **whoever has it can start the motor.**

You don't change `LINK_KEY` for this product. It isn't used.

## Putting it together

Finish all the soldering before the LiPo cell goes in, and **never cut or solder on the board while the pack is plugged in.**

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening, and crimp the BATTERY plug on.
2. Keep the four wall screw holes free: two are beside the board, and two are under the pack. Lay the antenna flat along a side wall.
3. Wire the pack: first OUT+ and OUT− to the flat half of the contacts, and the cell last, red to B+ and black to B−. Keep the cell's bare wires apart all the time, do not solder onto the cell itself, and if its plug has to go, change **one wire at a time**.
4. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.

## Testing it on the table

**Do this before any electrician comes.** You need a 24 V supply, two 24 V relays as K1 and K2, and four switches from 24 to R, M, T and V. Join A and B. No battery and no motor. Add the unit to the receiver's page first ([below](#setting-it-up), step 1). Feed all four switches by **one** wire from 24, because one test takes it out.

**Press Start only when the rest is over,** a minute after the last stop: before that, every unit refuses. And read the reason on the page: a locked unit says "It was stopped at the motor, or its protection tripped", and nothing else counts as a lock.

**Whenever K1 lets go, open M within a second,** as a contactor would, unless the table says otherwise. If you are later than 2 seconds, the unit locks. **To unlock it:** wait 3 seconds, open R alone for 2 seconds, and close it again. Do that after each row that locks it.

| Do this | It should |
|---|---|
| Close R, T and V, and open M. Press the XIAO's reset button, wait until the page hears the unit, and press Start within the first minute | refuse: the motor has to rest for a minute after the unit starts |
| Press Start after a minute | pull K1, then K2 for under a second. If you don't close M within 5 seconds, K1 lets go, the page shows `not_obeyed`, and a new start is refused |
| Unlock it. Start again after the rest, and close M | keep K1 and report `running` |
| Press Stop | drop K1 at once. Open M |
| While it runs, open R, and M within 2 seconds | drop K1, and stay off when you close R again |
| While it runs, open V and right after it M (low battery) | drop K1 and report `supply_fault`. Close V again: it stays off, and a start from the page works after the rest |
| While it runs, open M **and leave it open** (the red button). In another run, open T and right after it M (a trip) | drop K1, and refuse a start after the rest until you have closed T again and then opened R for 2 seconds |
| Lock it like that again. With M still open, take out the one wire that feeds the four switches for 5 seconds, and put it back (a loose 24 V wire) | still refuse a start until you have opened R alone for 2 seconds |
| While it runs, leave M closed and press Stop. Wait 6 seconds, then open M (K1 stuck, and somebody at the red button) | report `not_obeyed`, and refuse a start until you have opened R for 2 seconds |
| Connect the sensor with F3, with nothing through it | show a `current` close to 0. Take its wire off B: `current` disappears from the next report |
| While it runs, pull the 24 V, and open M | drop K1, and report `mains_on` = 0 from the battery |
| While it runs, switch the receiver off. Open M when K1 lets go | drop K1 after 15 minutes. Set `link_loss_min` to 3 for this test, and back again |
| While it runs, press the XIAO's reset button, and open M within a second | drop K1 within about a second, and stay off |

**If any of these fails, do not connect it to a motor.**

## Fitting it

**Choose the place first.** A dry indoor wall within 10 m of the motor panel, below 40 °C and out of the sun, because of the lithium cell. Not inside a metal cabinet, because no radio gets out. **Panel and unit stay out of the battery's box and room.** In a pump house with spray, put the unit in a bigger plastic box with a gasket.

1. Rings and watches off, insulated tools, and the battery's plus covered. The electrician takes the battery's **minus off first**, and puts it on after all other wires. Only F0 goes in later. Chargers and solar panels are taken off the battery before that, as their makers say.
2. Screw the case to the wall with **all four** screws, cables downward. Lay both cables in their grooves, and screw a cable bar down on each until it can't be pulled through. The sensor's thin lead comes in through the small hole between them. A cable tie through the tunnel under it holds it.
3. The panel is built and wired as in the diagram. The 24 V wires stay apart from the battery's wires, in their own sleeve or duct.
   With a meter and no power, S1's four contacts are checked in all three positions: Local closes only 13-14, Remote closes the other three, Off closes none. With S1 on Off, the green button's two terminals are open until it is pressed. KM's holding contact lies across them, so this checks both.
   The meter must also show **no connection between the converter's 24 V minus and the battery's minus or the chassis**, and **close to 0 Ω from the motor's frame to the battery's minus wire**, which is still off the battery.
4. **Giving it power,** in this order, with nothing charging:
   - F0 is out, and Q1 is off and locked. KM's marks and the sensor's arrow are right, and every main screw has its torque.
   - The battery's minus goes on.
   - A voltmeter from the battery's side of F0's holder to the minus at Q1 shows the right voltage, plus and minus the right way round.
   - F0 goes in. The meter shows the same at Q1's battery side.
   - Q1 stays off until step 7.
5. F1 is set to the current on the motor's plate, never above it. KV's limits are set as said [above](#the-battery-behind-it).
6. The warning sign goes on the motor and the panel.
7. **With Q1 off, take the motor's plus wire off and insulate its end.** Switch rules and orders from Boodskap off for this motor. Then switch Q1 on and try the control circuit:

   | Do this | KM should |
   |---|---|
   | Local: green, then red | come in, and drop at once |
   | Local: press red again and let go | **stay out until green is pressed** |
   | Local, KM in: F1's test button, then the emergency stop, then open KV's contact as its maker says | drop each time, and stay out until green is pressed |
   | Off: green | do nothing |
   | Remote, no order from the page: green | **do nothing** |
   | Remote, a minute after the last stop: Start, and after a while Stop, on the page | come in, and drop at once |

   After the red button or a trip on Remote, unlock the unit before the next start, as in the [table test](#testing-it-on-the-table), but with the selector.

   **The last test needs a bridge from R to 24.** Isolate, lock and prove dead before you put it in, and again before you take it out. It goes into the unit's own terminal PANEL, never into the panel: the contacts numbered 24 there carry the battery's voltage. With the selector on Local and the rest over, press Start on the page. K1 and K2 pull, K2 lets go within a second and K1 after about 5, and **KM must stay out.** If the relays don't pull, the test doesn't count. Take the bridge out.

   The emergency stop, F1 and KV are set right again.
8. Isolate, lock off, prove dead, and connect the motor. Start it on Local first. Check which way it turns: if it is wrong on a permanent magnet motor, isolate, prove dead and swap the two wires **at the motor**. With a field winding that changes nothing: its maker's diagram says how to swap the armature or the field alone. Compare the current with the plate, and with `current` on the page. They should agree within a few amperes. If the page shows 0 or no `current` at all, the sensor may be the wrong way round.
9. On Remote with the motor running,
   - press the red button. The motor has to stop, and stay off when you let go.
   - wait 3 seconds, turn the selector to Off for 2 seconds and back, and start again from the page after the rest. Press F1's test button. The motor has to stop, and the page has to show **`tripped`**. Reset F1, and turn the selector to Off and back.
   - start it again and switch Q1 off. KM has to drop. If it holds while the motor slows down, put that on the warning sign: **red button first, then Q1.**
10. After an hour of work, the electrician feels for warm lugs with a thermometer, isolates, and tightens every main screw again.

**Before you turn the selector from Remote to Local, stop the motor.** Turned quickly, the contactor may not drop out, and the motor runs on without the unit's limits.

**Once a year,** the electrician does this, with rules and orders from Boodskap switched off for this motor:

1. Step 9, and also the emergency stop and KV's contact while the motor runs.
2. With the motor stopped, the green button on Off, and then on Remote without an order: **the motor must not start.** Then the selector on Local, and the red button pressed and let go: it must stay off until green is pressed.
3. With the motor stopped by the page and the selector on Remote: isolate, lock off and prove dead, and measure that K1's contacts 11-14 and 21-24 and K2's contact 11-14 are open. Never measure this with only the 24 V off: the battery's voltage is still there. S1's four contacts and the green button's terminals are checked again as in step 3 above.
4. Still locked off, **measure each of KM's poles** between its own two terminals, with the wires on. None may show close to 0 Ω. Look at its contacts, if its maker allows opening it.
5. Look at the motor's brushes, and tighten every main screw again to its torque.

## Setting it up

1. Open the [receiver's](https://github.com/boodskap/lora-receiver) page. Under **Add a motor unit**, enter the unit's number and key. Do that at the receiver, and not over a network you share with others.
2. Give it a name that nobody can mistake, such as "Fish pond pump, 24 V".
3. Fill in the settings. The motor's maker says how often it may start and how long it may run. **Many small DC motors are made for a few minutes at a time only** (S2 or a percentage on the plate). For such a motor, set `max_run_min` to that time, `rest_s` to the time that it needs to cool, and `most_starts` low.

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 60 | Time between reports. A change is told at once |
| `rest_s` | 60 | Least rest between a stop and the next start, in seconds |
| `most_starts` | 50 | Most starts in 24 hours |
| `link_loss_min` | 15 | Off after this many minutes without the receiver. **At least 3 times `period_s`**, or it stops by itself with the receiver there. 0 keeps it running: only for a motor that does no harm when it runs on |
| `proof_s` | 5 | The contactor has to follow within this time |
| `max_run_min` | 60 | The longest run, in minutes. It also stops a forgotten motor. **It locks nothing:** a rule that still wants the motor on can start it again after `rest_s` |
| `normal_ma` | 0 | The motor's usual current in mA. **0 switches the check for a lost load off** |
| `dry_percent` | 60 | Below this share of `normal_ma` for 10 seconds, it takes the load for lost and stops the motor. It begins 10 seconds after the start |

**To set the check,** leave `normal_ma` on 0, let the motor do its usual work for some minutes, and read `current` with the battery half full. Enter it in mA (12.5 A is 12500). The current changes with the battery's voltage, so watch it for some days. Without a load a brushed motor often takes well under half, but that depends on the motor. Never run a pump dry to try it.

> [!CAUTION]
> **Orders from Boodskap and automatic rules start a motor that nobody is looking at.** Put the warning sign up first. Anybody who can use your Board can start the motor, so be careful whom you invite. A tank that is filled by a rule needs an overflow. Use a `LINK_KEY` of your own in the receiver and the sensor before you set a rule. The stop on a Board works only if you allowed it, and only while the internet does.

### What it reports

| Name | Meaning |
|---|---|
| `running` | the contactor is in, or the sensor sees more than 5% of its range although the contact says off. After a stop it turns to 0 only when that current is gone too. **Missing while `mains_on` is 0**, or while the 24 V wire to the contacts is loose, because the unit can't see the contactor without its 24 V |
| `remote_allowed` | the selector is on Remote |
| `tripped` | the overload relay has tripped, or the control voltage is missing. A pressed emergency stop shows as `running` = 0 only |
| `supply_fault` | the battery's voltage is bad, by KV |
| `not_obeyed` | the motor did not start or stop as told. **Send an electrician.** It stays until a new start works, or the selector was turned |
| `running_dry` | stopped because the current was far too low: no water, no load, a blown fuse or worn brushes |
| `refused` | why the last start was refused, as a [number](https://github.com/boodskap/lora-receiver/blob/main/protocol/PROTOCOL.md#orders-to-motor-units) |
| `sensor_fault` | the unit can't read its inputs, or the current sensor is missing although `normal_ma` is set. Without `normal_ma`, a missing `current` tells the same |
| `current` | amperes in the motor's wire. Below about 3% of the sensor's range it means little, and above the range it stops being right. Missing means that the sensor can't be believed |
| `run_time`, `starts_24h` | minutes of this or the last run, starts in the last 24 hours |
| `mains_on` | the unit's 24 V converter is on. The name comes from the products with mains |

**`running` = 0 does not mean that the motor is safe to touch.**

With a LoRaWAN gateway the unit can report, but it takes no orders there. The change to it restarts the unit, so a running motor stops. Use the home receiver. [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) is for the reports.

## The unit's own battery

It is there to report that the motor's battery or the converter is gone. With the supply connected, the XIAO keeps a full pack full, but charges with only about 50 mA. **To charge it the first time,** press the button at the pack's end, lift that end out, and plug a USB-C charger into the pack. It takes two to three hours. The unit listens all the time, so without its supply a full pack lasts a week or so by our estimate, not months.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented or unprotected cell. A cell that is kept full for years in a warm room can swell, so look at it once a year.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **The unit protects nothing by itself.** Fuses, overload relay and voltage relay do their work without it. The check for a lost load and the time limits are extras.
- **The stop order needs radio.** The receiver repeats it for a minute. If there is no answer, go there.
- **A motor that is started by hand on Local** runs without the unit's limits. Only F1 and KV watch it.
- **One direction only.** It can't reverse the motor, brake it or change its speed. After a stop the motor runs out by itself.
- **The rest time, the count of starts and the memory of the red button** begin again after the unit itself restarts, for example without its battery.
- `RESET_AT_MOTOR` in [`config.h`](firmware/dc_motor_switch/config.h) keeps the page from starting after the red button, a trip, or a start or stop that was not obeyed. Leave it on.
- **Privacy.** Orders and reports are signed, so they can't be forged without the key, but they are not encrypted.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the motor control unit and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 220 x 195 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This is a proof of concept. A company that takes it further should at least do this:

**Test what is only calculated**
- Hold and release times of the permit circuit at 0 to 60 °C, with every single part opened and shorted, one at a time.
- Thousands of starts and stops with real DC contactors and motors at 12, 24 and 48 V, also with the motor stuck, and what the contacts look like after them.
- The current sensor with ripple from brushes, with heat, and with several times its range at a start.
- A weak battery: starts from 9 V upward, chattering coils, and the converter's dips. Radio range beside sparking brushes.
- Surges, bursts and induced voltage on 10 m of panel cable, and swapped or shorted wires at every terminal.
- Heat in the closed case, and pull on the cables with a scale after weeks at 40 °C.

**Improve**
- Watch for too much current as well, and measure the battery's voltage.
- A second DC contactor in series, tested before each start, because welded contacts are the likeliest dangerous fault.
- One supply for 9 to 60 V on the board, and relays that take less power all day.
- Two permit relays with forced-guided contacts that are checked against each other before each start.
- One certified radio module on the board, signed updates by radio, and keys in a secure element.
- A DIN rail housing with an outside antenna, plug-in terminals, and a supply on board from a certified module.
- A record of who started what, and a second confirmation for starts from far away.

**Ask a test lab about**
- A risk assessment for the machine (ISO 12100) and its control circuit (IEC 60204-1). Whether a remote start is allowed at all depends on the machine.
- Control gear and electronic equipment: IEC 60947-5-1, IEC 62368-1 or IEC 61010-1, and electromagnetic compatibility for industry (IEC 61000-6-2 and -6-4).
- The motor panel as a whole: IEC 61439 for low-voltage assemblies, IEC 60947-4-1 for contactors on DC motors, and the rules for battery rooms (IEC 62485-2).
- Boats and vehicles have rules of their own, among them ISO 8846 on parts that must not light gas.
- India's quality control orders for switchgear and machinery, which have changed several times. Ask BIS for today's state.
- The lithium cell: IEC 62133-2, with BIS registration in India, and UN 38.3 for transport.
- Equipment type approval of the radio by India's WPC, and the rules of every other country of sale.

This list comes from general knowledge of such products. It is a start for that talk, and not a statement of which rules apply.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/dc_motor_switch`](firmware/dc_motor_switch) | The program. `motor_logic.h` decides when the motor may run, `panel.h` reads the board and the DC sensor. `sensor_node.h`, `sensor_link.h`, `order_node.h`, `order_link.h` and `own_key.h` are shared and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | The control unit, the same as in the [Motor Starter Add-on](https://github.com/boodskap/motor-starter-addon) but for two resistors: STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
