# Archive Humidity Monitor – Minimal Edition  
---

## Overview

This project implements a **basic humidity monitoring system** designed to support the **preservation of paper-based archives** in environments with limited resources.  
It was developed as part of the research project:

> **Setiawan, R.H., Shobaruddin, M., & Putra, E. (2025).**  
> *Automatic Humidity Monitoring System for Archive Preservation: Integration of Arduino with ISO 11799:2016 Standard.*  
> *Knowledge Garden: International Journal of Library Studies, 3(1).*  
> [Read the paper](https://jkg.ub.ac.id/index.php/jkg/article/view/30)

The goal of this open release is to **make the core system publicly accessible** so that any library, archive, or museum—especially those in underfunded or tropical regions—can replicate and maintain environmental monitoring without specialized equipment or expertise.

---

## System Description

The system monitors **ambient humidity** using an **Arduino Uno Rev 3** and a **DHT11 sensor**.  
When humidity levels deviate from the recommended range (based on ISO 11799:2016 for archival storage), the system provides **visual and audio alerts** to prompt corrective action.

### Features
- Real-time humidity detection and classification  
- Three alert levels (Normal, Warning, Critical)  
- Visual indicator via LEDs and LCD display  
- Audible alert via buzzer  
- Simple calibration and maintenance  
- Offline operation (no network connection required)

---

## Hardware Requirements
- Arduino Uno R3 (Main microcontroller)
- DHT11 Sensor (Humidity Sensor)
- 16x2 LCD (I2C optional) (Display for humidity values and status)
- Piezzo Electric Buzzer (Audio Alert)
- LED (Visual Indicator)
- Jumper wires, resistors, breadboard

---

## Setup Guide

1. **Connect Components** according to the wiring diagram.  
2. **Upload the code** to your Arduino board using the Arduino IDE.  
3. **Power on the system.** The LCD will display the current humidity level.  
4. **Observe the indicator:**  
   - ✅ *Green* – Within ISO 11799 recommended range  
   - ⚠️ *Yellow* – Slight deviation (±2%–5%)  
   - 🔴 *Red + Buzzer* – Critical deviation (>±5%)
5. **Take preservation action** (e.g., dehumidifier, ventilation) when warnings appear.

---

## ISO 11799:2016 Reference

This system was designed with reference to **ISO 11799:2016 – Information and documentation — Document storage requirements for archive and library materials.**  
While simplified, it helps maintain humidity levels within recommended ranges for paper preservation and promotes environmental monitoring aligned with international best practices.

---

## Design Philosophy

This minimal version intentionally avoids network connectivity, data logging, or complex calibration.  
Its purpose is **sustainability and accessibility**, not sophistication.

> “Developed in response to the realities of underfunded preservation environments, this tool is designed to prevent preventable losses with minimal means.”

---

## License

This version is released under the **MIT License** for maximum accessibility.  
You are free to use, modify, and distribute it with attribution.

See the [LICENSE](./LICENSE) file for full terms.

> This repository represents the *minimal open-source edition* corresponding to the academic publication above.

---

## Citation

If you use or adapt this project in your institution, please cite:
Automatic Humidity Monitoring System for Archive Preservation: Integration of Arduino with ISO 11799:2016 Standard. (2025). Knowledge Garden: International Journal of Library Studies, 3(1), 83-96. https://doi.org/10.21776/ub.knowledgegarden.2025.3.1.30

### Industrial Design (Patents Pending - https://pdki-indonesia.dgip.go.id/detail/e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855)

The device’s physical layout, including LED, buzzer, and LCD placement, was developed as an industrial design prior to publication.  
For legal reasons, detailed design schematics are patented and **not included** in this repository.  

The open-source Arduino code and wiring instructions are fully functional and can be used with alternative, community-adaptable layouts.

