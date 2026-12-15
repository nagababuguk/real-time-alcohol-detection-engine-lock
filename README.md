# Real-Time Alcohol Detection and Engine Locking System

An Arduino-based safety prototype that monitors a driver's breath for alcohol, locks the (simulated) engine when the reading crosses a threshold, raises a local alarm, and texts the vehicle's GPS location to pre-set contacts.

> **Final-year BSc project** | BSc Electronics and Communication Technology, Loyola Academy Degree & PG College (Autonomous, affiliated to Osmania University), Hyderabad | Academic year 2022-23
>
> *This repository was created after graduation to document the project. The original work was completed in 2022-23.*

![Working prototype](docs/images/prototype.jpeg)

## Problem

Drink driving is a major cause of road accidents worldwide. This project explores a low-cost in-vehicle system that stops a drunk driver from starting the vehicle, and also reacts if alcohol is detected while driving.

## What the system does

- Continuously reads breath alcohol level from an **MQ-3 sensor** on analog pin `A0`
- Shows the live sensor value on a **16x2 LCD**
- If the value exceeds the threshold (`400` on the 0-1023 ADC scale in the code):
  - **Locks the engine**: the DC motor, used as the engine stand-in in the demo, is switched off
  - Sounds a **buzzer** and flashes an **LED**
  - Reads coordinates from a **NEO-6M GPS** module
  - Sends an **SMS with a Google Maps link** to three emergency contacts via a **SIM900A GSM** module
  - Shows "High Alcohol / Engine Locked" on the LCD
- Covers both cases: alcohol present at start-up, and alcohol detected after the engine is running

## Hardware

| Component | Role |
|---|---|
| Arduino UNO (ATmega328P) | Main controller |
| MQ-3 alcohol sensor | Breath alcohol sensing |
| SIM900A GSM module | SMS alerts |
| NEO-6M GPS module | Vehicle location |
| 16x2 LCD | Status display |
| DC motor with driver (BC547 / L293D) | Simulated engine |
| Buzzer and LED | Local alarm |
| Power bank | Power supply |

## How it works

| Block diagram | Flow chart |
|---|---|
| ![Block diagram](docs/images/block-diagram.jpeg) | ![Flow chart](docs/images/flow-chart.png) |

![Circuit diagram](docs/images/circuit-diagram.png)

1. Power on; the LCD shows a welcome message.
2. The Arduino reads the MQ-3 value in a loop and keeps the motor running while the reading is below the threshold.
3. On a reading above the threshold, the motor pin goes LOW, the alarm starts, GPS data is read and SMS alerts go out.
4. The system stays in a locked alarm state until it is reset.

## Repository structure

```
.
├── src/alcohol_engine_lock/alcohol_engine_lock.ino   # Arduino sketch
├── docs/
│   ├── Project_Report.docx                           # Full project report
│   ├── Project_Presentation.pptx                     # Presentation slides
│   └── images/                                       # Diagrams and prototype photo
├── LICENSE
└── README.md
```

## Running it

1. Install the Arduino IDE and the **TinyGPSPlus** library (the `SoftwareSerial` and `LiquidCrystal` libraries are bundled).
2. Open `src/alcohol_engine_lock/alcohol_engine_lock.ino`.
3. Replace the placeholder numbers (`number1`-`number3`) with your own contacts.
4. Wire the components following `docs/images/circuit-diagram.png`, then upload to an Arduino UNO.
5. Let the MQ-3 warm up before testing, and tune the threshold `a` for your sensor.

## Limitations and future work

- The MQ-3 gives a relative reading, not a calibrated blood or breath alcohol concentration, so the threshold needs calibration against a reference device.
- Breath-based sensing can be bypassed (for example, covering the sensor or having someone else blow), so a real product would add identity or touch-based verification.
- The demo uses a DC motor in place of a real ignition or engine control circuit.
- Ideas for next steps: calibrated sensor, steering-wheel touch sensor, event logging and data analysis, a mobile app for contacts and alerts.

## Author

**Naga Babu Goudaperu**, MSc Big Data and Data Science, Northumbria University London
[LinkedIn](https://linkedin.com/in/goudaperu-nagababu)

## License

MIT, see [LICENSE](LICENSE).
