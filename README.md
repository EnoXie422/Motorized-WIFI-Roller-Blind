# Motorized Wi-Fi Roller Blind

An IoT roller-blind actuator that opens and closes from a smartphone over Wi-Fi
through the Blynk cloud. The full design covers mechanical (FDM-printed
enclosure and shaft coupling), electrical (custom two-layer PCB in Altium
Designer), and firmware (Arduino / ESP8266) layers.

Course project for **BE204 — Comprehensive Engineering Practice**, Faculty of
Innovation Engineering, Macau University of Science and Technology, Spring 2025.

| | |
|---|---|
| **MCU** | WeMos D1 Mini (ESP8266) |
| **Actuator** | 28BYJ-48 5 V stepper motor |
| **Driver** | ULN2003AN Darlington array |
| **Power** | 12 V DC barrel jack → L7805 linear regulator → 5 V rail |
| **Cloud** | Blynk (virtual pins V0 = close, V1 = open) |
| **PCB** | 2-layer, Altium Designer, fabricated by PCBWay |
| **Mechanical** | FDM 3D-printed enclosure, shaft coupling, end caps |
| **Total BOM** | ≈ 40 RMB (≈ USD 5.6) |

---

## Demo

![Final assembly: roller blind shaft, drive mechanism, and Wi-Fi controller in its enclosure](docs/images/hero_final_assembly.jpg)

---

## Repository layout

```
.
├── firmware/                    Arduino sketch (PlatformIO-compatible)
│   ├── RollerBlindControl.ino   Improved v1.1 (secrets externalised, Blynk-safe loop)
│   ├── secrets.h.example        Template for Wi-Fi and Blynk credentials
│   └── archive/
│       └── RollerBlindControl_v1.0_course_submission.ino
│                                Original sketch as submitted for grading
├── hardware/
│   ├── BOM.md                   Bill of materials with unit cost
│   ├── schematic/               Altium Designer source + PDF export
│   ├── pcb/                     Gerber files for PCB fabrication
│   └── 3d/                      STL files for the printed parts
├── docs/
│   ├── proposal.pdf             10 Apr 2025 — initial project proposal
│   ├── final-report.pdf         8 May 2025 — final report and assembly photos
│   └── images/                  Schematic export, PCB renders, build photos
├── LICENSE                      MIT
└── README.md
```

---

## System overview

```
 +------------+   Wi-Fi    +-------------+    GPIO     +-------------+    shaft
 |  Phone +   +<---------->| WeMos D1    +------------>| ULN2003AN   +------------+
 |  Blynk App |   (Blynk   | Mini        | 4 × digital | Darlington  |            |
 +------------+    cloud)  | (ESP8266)   |             | driver      |            |
                           +------+------+             +------+------+            |
                                  |                           |                   v
                              3.3 V LDO                  4-phase drive       +---------+
                                  ^                           |              | 28BYJ-48|
                                  |                           +------------->| stepper |
                       +----------+----------+                                +----+----+
                       | L7805 5 V linear    |<---- 12 V DC barrel jack            |
                       | regulator           |                                     |
                       +---------------------+                                     v
                                                                           Roller blind
                                                                              shaft
```

- **V0** (Blynk virtual pin) — momentary "close" command
- **V1** (Blynk virtual pin) — momentary "open" command
- The firmware drives the 4-phase 28BYJ-48 with a **4-step single-phase (wave)
  drive sequence**, with a configurable per-phase dwell (`STEP_DELAY_MS`).

## Schematic

Full circuit diagram (Altium Designer, REV 1.0, Apr 2025):

![Schematic of the Roller Blind WiFi Controller](hardware/schematic/RollerBlindController_schematic.jpg)

The 12 V barrel input is regulated down to 5 V by a L7805 linear regulator,
which powers both the WeMos D1 Mini (via its on-board 3.3 V LDO) and the
ULN2003AN driver. The four GPIOs D5–D8 drive the four phases of the 28BYJ-48
through CN1.

## Breadboard wiring (for quick prototyping)

For users who want to replicate the project on a breadboard before fabricating
the PCB:

![Breadboard wiring diagram (Fritzing)](docs/images/wiring_breadboard_fritzing.jpg)

| WeMos D1 Mini | → | ULN2003 driver board |
|---------------|---|----------------------|
| D8 (GPIO15)   | → | IN1                  |
| D7 (GPIO13)   | → | IN2                  |
| D6 (GPIO12)   | → | IN3                  |
| D5 (GPIO14)   | → | IN4                  |
| 5V            | → | + (driver VCC)       |
| GND           | → | − (driver GND)       |

Additional photos of the fabricated PCB, 3D-printed enclosure, and final
installation are documented in `docs/proposal.pdf` and `docs/final-report.pdf`.

---

## Build instructions

### 1. Fabricate the PCB

Send the Gerbers in [`hardware/pcb/`](hardware/pcb) to any PCB house (the
prototype used PCBWay, 2-layer, HASL finish, ≈ 25 × 60 mm).

### 2. Print the enclosure

Slice the STLs in [`hardware/3d/`](hardware/3d) for FDM with these settings:

- Material: PLA (PETG also works)
- Layer height: 0.20 mm
- Walls: 3 perimeters
- Infill: 30 % gyroid
- Supports: only on the enclosure base for the USB cutout

### 3. Solder and assemble

Reflow / hand-solder the through-hole BOM (no SMD parts other than C2/C3 0805
decoupling caps if you choose to populate them). The 28BYJ-48 plugs directly
into CN1 with its 5-pin XH connector.

### 4. Flash the firmware

```bash
# clone
git clone https://github.com/<your-handle>/motorized-wifi-roller-blind.git
cd motorized-wifi-roller-blind/firmware

# create your own secrets file
cp secrets.h.example secrets.h
# edit secrets.h with your Wi-Fi SSID/password and Blynk auth token
```

Open `RollerBlindControl.ino` in Arduino IDE 2.x:

1. Install the **ESP8266 board package** (Boards Manager → "esp8266 by ESP8266
   Community"; tested with v3.1.2).
2. Install the **Blynk library** (Library Manager → "Blynk" by Volodymyr
   Shymanskyy; tested with v1.3.2).
3. Select board: `LOLIN(WEMOS) D1 R2 & mini`.
4. Compile and upload over USB.

### 5. Configure the Blynk app

Create a Blynk template called `RollerBlindControl` with two **datastreams**:

| Pin | Type   | Name          | Min | Max |
|-----|--------|---------------|-----|-----|
| V0  | Int    | `close_cmd`   | 0   | 1   |
| V1  | Int    | `open_cmd`    | 0   | 1   |

Add two push buttons in the mobile dashboard, mapped to V0 and V1.

---

## Build gallery

Build progression from bare components to the installed unit.

**1. All parts laid out before assembly:**

![All electronic components and the bare PCB laid out](docs/images/bom_layout.jpg)

**2. PCB fully populated and soldered (top view):**

![Soldered PCB with the D1 Mini, ULN2003, L7805, capacitors, DC jack, and motor connector](hardware/pcb/pcb_assembled.jpg)

**3. 3D-printed mechanical parts:**

![FDM-printed enclosure, motor mount, idler housing, drive gears, and coupling](hardware/3d/printed_parts.jpg)

**4. Drive mechanism assembled (stepper + gear train on the printed mount):**

![28BYJ-48 stepper coupled into the 3D-printed gearbox mount, next to the controller PCB](docs/images/drive_mechanism.jpg)

**5. Final assembly — controller in its enclosure, drive end mounted to the
roller-blind tube:**

![Roller-blind tube on the left, controller PCB inside its 3D-printed enclosure on the right, powered by a USB → 9 V DC adapter](docs/images/hero_final_assembly.jpg)

---

## Changes from the original course submission (v1.0 → v1.1)

The original sketch submitted on 8 May 2025 is preserved in
[`firmware/archive/`](firmware/archive). After the course ended, the following
improvements were applied for the published version:

1. **Credentials externalised.** Wi-Fi SSID, Wi-Fi password, and the Blynk auth
   token are now read from `secrets.h` (which is `.gitignore`-d). The original
   sketch hard-coded them in the source file.
2. **Blynk is now serviced during motion.** The original used a tight 3000-step
   loop with a per-step `delay()`, which blocked `Blynk.run()` for the full
   ~24 s travel and risked a heartbeat timeout. v1.1 calls `Blynk.run()`
   periodically inside the motion loop and also allows the user to interrupt
   motion mid-travel by releasing the button.
3. **Coils are released after motion.** v1.0 left whichever phase was last
   energised on, drawing current and heating the motor. v1.1 calls
   `releaseCoils()` after each travel.
4. **Step sequence is now table-driven** instead of four `digitalWrite` blocks,
   which makes it easy to switch between wave, full-step, and half-step modes.
5. **Naming corrected.** The old `ROLLERTIME` (used as a step count, not a
   time) is renamed `STEPS_FULL_TRAVEL`.

These changes do not affect the hardware or PCB.

---

## Authors

- **Xie Wen-hao**
- **Luo Zi-ye**

Supervised by the Faculty of Innovation Engineering, MUST.

## License

[MIT](LICENSE) — feel free to fork and build your own.

## References & acknowledgements

This project is an **educational re-implementation** built on top of
community resources. It is not a novel design; it is a from-scratch rebuild
(our own PCB layout, firmware, and re-tuned mechanical files) of a project
class that is well-trodden in the maker community. We owe credit to:

- **Reference open-source project** — initial inspiration and overall
  architecture (ESP8266 + ULN2003 + 28BYJ-48 + Blynk) came from
  `https://www.instructables.com/DIY-Motorized-WiFi-Roller-Blind-ESP8266-Blynk/`. Our schematic, PCB layout in
  Altium, and Arduino firmware were drawn / written from scratch in our
  own tools.
- **3D-printed mechanical parts** — adapted from open-source designs found
  online; we re-tuned shaft diameter, gear pitch, and the 608ZZ idler-bearing
  seat to fit our specific blind tube. The STLs in `hardware/3d/` are the
  modified versions actually printed for this build.
- **Library / framework credits**:
  - ESP8266 Arduino core — ESP8266 Community
  - Blynk library — Volodymyr Shymanskyy

If you recognise your work in this repository and the attribution above is
incomplete or incorrect, please open an issue and I will fix it.
