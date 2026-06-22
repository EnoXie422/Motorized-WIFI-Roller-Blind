# Schematic

Full circuit schematic for the Roller Blind WiFi Controller (ESP8266).

| File | Description |
|------|-------------|
| `RollerBlindController_schematic.jpg` | Rendered schematic, REV 1.0, drawn in Altium Designer |

![Schematic](RollerBlindController_schematic.jpg)

## Power section

- **DC1** (DC005-2.0MM barrel jack) — 12 V DC input
- **U8** (L7805ABV) — 12 V → 5 V linear regulator
- **C1** (100 µF) — bulk input cap
- **C2** (100 nF) — output decoupling cap

## Control section

- **U1** (WeMos D1 Mini, ESP8266) — Wi-Fi MCU, powered from the 5 V rail
  through its onboard 3.3 V LDO
- GPIOs D8 / D7 / D6 / D5 → ULN2003 inputs IN1–IN4

## Driver section

- **U2** (ULN2003AN) — Darlington array, drives the 4 phases of the stepper
  from a separate +12 V rail (the stepper's internal coil voltage is 5 V but
  driving from 12 V via the Darlington gives more usable torque at the cost
  of higher coil dissipation; tune `STEP_DELAY_MS` accordingly)
- **C3** (100 nF) — supply decoupling for the ULN2003
- **CN1** (B5B-XH-A) — 5-pin connector to the 28BYJ-48 motor

## To add later

- `RollerBlindController.SchDoc` — Altium source file
- `RollerBlindController_schematic.pdf` — vector PDF export (recommended for
  reviewers who want to zoom in without losing resolution)
