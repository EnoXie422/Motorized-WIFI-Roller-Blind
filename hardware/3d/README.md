# Mechanical / 3D-printed parts

FDM-printed enclosure, motor mount, idler bearing housing, drive gears, and
shaft coupling.

![Printed parts laid out: controller enclosure base, motor + gearbox mount, idler housing, large and small drive gears, and the coupling insert](printed_parts.jpg)

The set above includes (top to bottom in the photo):

- **Controller enclosure base** — holds the PCB; matching lid screws onto the
  side mounting ears
- **Motor mount + gearbox housing** — fits the 28BYJ-48 stepper at one end and
  exposes the output shaft through the round window
- **Idler bearing housing** — small bowl-shaped part that seats the 608ZZ
  bearing at the far end of the blind tube
- **Drive gears** — two larger gears (compound reduction) plus a small pinion
  that press-fits onto the stepper's brass output shaft

Print settings used:

| Setting        | Value           |
|----------------|-----------------|
| Material       | PLA             |
| Nozzle         | 0.4 mm          |
| Layer height   | 0.20 mm         |
| Walls          | 3               |
| Infill         | 30 %, gyroid    |
| Supports       | minimal, base   |

## To add later

- `*.stl` — individual STL files for each part above (so others can re-print)
- `assembly.STEP` — full assembly for CAD-aware reviewers
