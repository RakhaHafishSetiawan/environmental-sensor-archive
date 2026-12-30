# Archive Humidity Monitor – Minimal Edition

## Overview

A basic humidity monitoring system for preserving paper-based archives in
resource-limited environments. It was developed as part of the research project:

> **Setiawan, R.H., Shobaruddin, M., & Putra, E. (2025).**
> *Automatic Humidity Monitoring System for Archive Preservation: Integration
> of Arduino with ISO 11799:2016 Standard.*
> *Knowledge Garden: International Journal of Library Studies, 3(1), 83–96.*
> [Read the paper](https://jkg.ub.ac.id/index.php/jkg/article/view/30)

The goal of this open release is to make the core system publicly accessible so
that any library, archive, or museum—especially those in underfunded or tropical
regions—can replicate and maintain environmental monitoring without specialized
equipment or expertise.

## System Description

The system monitors ambient humidity using an **Arduino Uno Rev 3** and a
**DHT11 sensor**. When humidity fluctuation departs from the recommended range
(based on ISO 11799:2016 for archival storage), the system provides visual and
audio alerts to prompt corrective action.

### Features

- Real-time humidity detection and classification
- Three alert levels (Normal, Warning, Critical)
- Visual indicators via LEDs and LCD display
- Audible alert via buzzer
- Simple calibration and maintenance
- Offline operation (no network connection required)

## Repository Structure

```text
.
├── docs/
│   ├── assets/
│   │   └── wiring.png             # Wiring diagram
│   └── wiring.md                  # Component wiring guide
├── firmware/
│   └── archive_humidity_monitor/
│       └── archive_humidity_monitor.ino   # Arduino sketch
├── .gitignore
├── LICENSE
└── README.md
```

## Hardware Requirements

- Arduino Uno R3 (main microcontroller)
- DHT11 sensor (humidity sensor)
- 16x2 I2C LCD (display for humidity values and status)
- Piezoelectric buzzer (audio alert)
- Green, yellow, and red LEDs (visual indicator)
- Jumper wires, resistors (~220Ω), breadboard

## Software Requirements

Install the following libraries through the Arduino IDE Library Manager:

- **DHT sensor library** by Adafruit (with its dependency *Adafruit Unified
  Sensor*)
- **LiquidCrystal I2C** by Frank de Brabander

## Setup Guide

1. Connect components according to the [wiring guide](docs/wiring.md).

   ![Wiring diagram](docs/assets/wiring.png)
2. Open `firmware/archive_humidity_monitor/archive_humidity_monitor.ino` in the
   Arduino IDE and upload it to your board.
3. Power on the system. The LCD shows the current humidity level.
4. Observe the indicator:
   - Green – within ISO 11799 recommended range
   - Yellow – slight deviation (±2%–5%)
   - Red + buzzer – critical deviation (>±5%)
5. Take preservation action (e.g., dehumidifier, ventilation) when warnings
   appear.

## ISO 11799:2016 Reference

This system was designed with reference to **ISO 11799:2016 – Information and
documentation — Document storage requirements for archive and library
materials.** While simplified, it helps maintain humidity levels within
recommended ranges for paper preservation and promotes environmental monitoring
aligned with international best practices.

## Design Philosophy

This minimal version intentionally avoids network connectivity, data logging,
and complex calibration. Its purpose is sustainability and accessibility, not
sophistication.

> "Developed in response to the realities of underfunded preservation
> environments, this tool is designed to prevent preventable losses with minimal
> means."

## License

This version is released under the **MIT License** for maximum accessibility.
You are free to use, modify, and distribute it with attribution.

See the [LICENSE](./LICENSE) file for full terms.

> This repository represents the *minimal open-source edition* corresponding to
> the academic publication above.

## Citation

If you use or adapt this project in your institution, please cite:

Automatic Humidity Monitoring System for Archive Preservation: Integration of
Arduino with ISO 11799:2016 Standard. (2025). *Knowledge Garden: International
Journal of Library Studies*, 3(1), 83–96.
https://doi.org/10.21776/ub.knowledgegarden.2025.3.1.30

## Industrial Design

The device's physical layout, including LED, buzzer, and LCD placement, was
developed as an industrial design prior to publication. For legal reasons,
detailed design schematics are patented (**Patents Granted**:
<https://pdki-indonesia.dgip.go.id/detail/e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855>)
and are **not included** in this repository.

The open-source Arduino code and wiring instructions are fully functional and
can be used with alternative, community-adaptable layouts.
