# PCB

2-layer controller PCB, fabricated by **PCBWay**, ≈ 25 × 60 mm,
1 oz copper, HASL finish, green soldermask.

## Photos

### Bare board (as received from the fab)

| Top (component side, with silkscreen) | Bottom (solder side) |
|---------------------------------------|----------------------|
| ![PCB top](pcb_top_blank.jpg)         | ![PCB bottom](pcb_bottom_blank.jpg) |

### After hand-soldering

| Top — fully populated | Bottom — solder joints |
|-----------------------|------------------------|
| ![PCB assembled](pcb_assembled.jpg) | ![PCB bottom soldered](pcb_bottom_soldered.jpg) |

The D1 Mini sits in the central footprint (its Wi-Fi antenna lines up with
the `ANTENNA` keep-out on the silkscreen), the ULN2003AN goes in U2 (with an
IC socket so it can be swapped), L7805 in U8, the DC barrel jack in DC1, and
the 5-pin XH header in IND (motor connector). C1 is the 100 µF bulk cap, C2
and C3 are 100 nF decoupling caps.

## To add later

- `RollerBlindController.PcbDoc` — Altium PCB source file
- `RollerBlindController_Gerber.zip` — Gerbers + drill files, ready to send
  to a PCB house (PCBWay / JLCPCB / OSH Park)
- `RollerBlindController_BOM.csv` — Pick-and-place BOM (optional)
