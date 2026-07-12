# Automated Traffic Signal in a Connected Environment

An IoT-based automated traffic signal system that cycles autonomously between Red and Green, and pushes real-time signal status to a driver's phone via the Blynk app when their registered RFID tag is scanned — helping drivers make informed decisions and reducing sudden braking at intersections.

Final Year Project — B.Tech Information Technology, Sathyabama Institute of Science and Technology. Presented as a research paper at **ICOEI-2025** (8th International Conference on Trends in Electronics and Informatics).

## Problem

Traditional traffic signals give drivers no advance information — they only see the light change once they're already close, leading to sudden braking, harsh acceleration, and increased violations/fines at signal cameras. This project addresses that gap using low-cost, scalable IoT hardware.

## How it works

![Architecture Flow](images/architecture_flow.png)

1. The **NodeMCU (ESP8266)** runs a local, self-cycling traffic signal simulation: it increments red/green timers each loop and switches the physical LEDs (and LCD display) between Red and Green once each phase's threshold is reached — this happens continuously, independent of any vehicle.
2. An **MFRC522 RFID reader** continuously scans for a card. When a registered vehicle's RFID tag is presented:
   - The tag's UID is checked against a list of authorized UIDs in the firmware.
   - If **authorized**, the current signal state is pushed to the cloud via **Blynk** (`Blynk.logEvent` + `Blynk.virtualWrite`), triggering a real-time notification to the driver's phone.
   - If **not authorized**, the LCD displays "Access Denied" and no notification is sent.
3. The **Blynk mobile app** on the driver's phone receives the push notification/event with the current signal status, so the driver knows whether to expect Red or Green before reaching the intersection.

This design means the signal itself operates autonomously (like a real traffic light), while RFID acts as the driver-identification layer that gates who receives cloud notifications — rather than every passing vehicle triggering an alert.

## Hardware

| Component | Role | Pin (from source) |
|---|---|---|
| NodeMCU (ESP8266) | Central controller — Wi-Fi enabled, no extra module needed | — |
| MFRC522 RFID reader + tags | Driver identification / access control | SS: `D4`, RST: `D0` |
| 16x2 I2C LCD | Local signal status display | I2C address `0x27` |
| Green LED | Local signal state — Green phase | `3` |
| Red LED | Local signal state — Red phase | `D8` |
| 12V battery | Power supply | — |

![Hardware Prototype](images/hardware_prototype.png)

## Software

- **Arduino IDE / C++** — NodeMCU firmware (RFID reading, LED/LCD control, Blynk communication)
- **Blynk platform** — cloud relay + mobile app for real-time driver notifications

![Blynk Notifications](images/blynk_notifications.png)
![Blynk Dashboard](images/user_interface.png)

## Results

From the project's testing (see full report in `/docs`):

| Metric | Result |
|---|---|
| Vehicle detection efficiency | Improved from 75% → 83% across test iterations |
| Signal notification efficiency | 80–82% |
| Precision & reliability | 79–83% |
| Simulated wait-time reduction | ~30% vs. fixed-timer signal |
| Notification delivery | Within 2–3 seconds of vehicle detection |
| Driver advance notice | 8–10 seconds before reaching signal |

Tested across 4 simulated intersection scenarios.

## Repository contents

```
traffic-signal-connected-environment/
├── traffic_signal_notifier.ino   # NodeMCU firmware (RFID + Blynk)
├── images/                       # Architecture diagram, prototype photos, app screenshots
├── docs/                         # Full project report & conference paper (PDF)
├── LICENSE
└── README.md
```

> **A note on this repository's code.** `traffic_signal_notifier.ino` is transcribed exactly from the Appendix (Source Code) of the final submitted project report — every line, variable name, and comment matches the original firmware. The Blynk Template ID and RFID card UIDs shown are the actual values used in the working prototype, published here as the author has chosen to keep them public.

## Setup

1. Install the Arduino IDE and add the ESP8266 board package.
2. Install libraries: `Blynk` (BlynkEdgent), `MFRC522`, `LiquidCrystal_I2C`.
3. Wire up the NodeMCU, RFID reader, LEDs, and LCD per the pin table above.
4. In the Blynk app, set up a project matching the Template ID in the code, with virtual pins V0–V2 (green LED widget, red LED widget, alert value).
5. Update the RFID UID list in the `if` condition (`"23 2B 47 1C"`, etc.) to match your own RFID tags — these encode which cards are authorized to trigger notifications.
6. Flash to the NodeMCU. The signal will begin cycling automatically; presenting an authorized RFID tag will push the current status to Blynk.

## Future Enhancements

- Vehicle-to-Infrastructure (V2I) and Vehicle-to-Vehicle (V2V) communication
- Machine-learning-based predictive signal control
- 5G/Edge computing for lower-latency updates
- Multi-modal traffic management (public + private vehicles)

## Citation

If referencing this work, please cite:

> K. A, M. D, and S. Revathy, "Automated Traffic Signal in Connected Environment," presented at the 8th International Conference on Trends in Electronics and Informatics (ICOEI-2025), SCAD College of Engineering, Tirunelveli.

Full papers available in [`/docs`](./docs).

## License

Released under the [MIT License](./LICENSE).

## Authors

**Karthik A**, **Mukeshraj D** — B.Tech Information Technology
Guided by **Dr. S. Revathy**, Professor, Dept. of Information Technology, Sathyabama Institute of Science and Technology
