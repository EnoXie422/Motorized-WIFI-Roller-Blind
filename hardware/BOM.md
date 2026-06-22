# Bill of Materials

Total: **40.22 RMB ≈ 5.6 USD** (excluding the FDM filament and the PCB
fabrication, both of which were sourced through the lab).

Prices are 2025 Q2 retail in mainland China (Taobao / LCSC).

| # | Reference | Part                          | Qty | Unit cost (RMB) | Notes                            |
|---|-----------|-------------------------------|-----|-----------------|----------------------------------|
| 1 | C1        | 100 µF / 16 V electrolytic    | 1   | 0.11            | Bulk cap on the 12 V input       |
| 2 | C2, C3    | 100 nF / 50 V ceramic (0805 or thru-hole) | 2 | from lab    | Decoupling for L7805 and ULN2003 |
| 3 | CN1       | B5B-XH-A (LF)(SN) header       | 1   | 0.40            | 5-pin connector for 28BYJ-48     |
| 4 | DC1       | DC005-2.0MM barrel jack        | 1   | 0.14            | 12 V power input                 |
| 5 | U1        | WeMos D1 Mini (ESP8266)        | 1   | 10.90           | MCU + Wi-Fi                      |
| 6 | U2        | ULN2003AN                      | 1   | 4.20            | Darlington array (16-DIP)        |
| 7 | U3        | L7805ABV                       | 1   | 0.82            | 12 V → 5 V linear regulator      |
| 8 | —         | 16-pin narrow DIP socket       | 1   | 0.10            | For U2                           |
| 9 | —         | 608ZZ deep-groove ball bearing | 1   | 0.65            | Idler bearing on the blind shaft |
| 10| M1        | 28BYJ-48 stepper motor (5 V)   | 1   | 3.90            | 4-phase                          |
| 11| —         | 9 V / 12 V wall adapter        | 1   | 13.00           | Power supply                     |
| 12| —         | FDM 3D printing                | —   | from lab        | PLA, enclosure + coupling        |
| 13| —         | 2-layer PCB fabrication        | 1   | 6.00            | PCBWay, ≈ 25 × 60 mm             |
|   |           | **Total**                      |     | **40.22 RMB**   |                                  |

## Notes

- The PCB was designed to fit either a 9 V or a 12 V barrel adapter. The
  L7805's dropout (~2 V) and the ~250 mA draw of the stepper at stall make
  9 V the practical minimum.
- C2 and C3 are listed as "from lab" because they were pulled from the
  lab's bulk parts bin; they're standard 100 nF ceramics and any equivalent
  works.
- 608ZZ is the same bearing used in skateboards and 3D-printer extruders — a
  near-universal commodity part.
