# Wiring Guide

Wiring diagram for the **Archive Humidity Monitor – Minimal Edition**.

![Wiring diagram](assets/wiring.png)

| Component | Pin on Component | Connects To (Arduino) | Notes |
| --- | --- | --- | --- |
| DHT11 sensor | VCC | 5V | Power supply |
| DHT11 sensor | GND | GND | Ground |
| DHT11 sensor | DATA | D3 | Humidity data |
| 16x2 LCD (I2C) | VCC | 5V | Power supply |
| 16x2 LCD (I2C) | GND | GND | Ground |
| 16x2 LCD (I2C) | SDA | A4 | I2C data |
| 16x2 LCD (I2C) | SCL | A5 | I2C clock |
| LED – Green | Anode (+) | D11 | Via 220Ω resistor |
| LED – Green | Cathode (–) | GND | |
| LED – Yellow | Anode (+) | D12 | Via 220Ω resistor |
| LED – Yellow | Cathode (–) | GND | |
| LED – Red | Anode (+) | D13 | Via 220Ω resistor |
| LED – Red | Cathode (–) | GND | |
| Buzzer | Positive (+) | D10 | |
| Buzzer | Negative (–) | GND | |

## Notes

- All components share a common ground (GND) with the Arduino.
- Resistors (~220Ω) are required on each LED anode to prevent overcurrent.
- The I2C LCD default address is `0x27` (as used in the Arduino sketch).
- Delay times and thresholds are defined in `firmware/archive_humidity_monitor/archive_humidity_monitor.ino`.
