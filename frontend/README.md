# HOME SAFETY SYSTEM

## Description

The home safety system is a home monitoring and alert system built using the seeed WIO Terminal and multiple environmental sensors. The web app, built with Vue.js, enables users to monitor their home environment using live sensor data.

The system detects abnormal values such as fire, motion, and loud noise. When an abnormal value is detected, the system enters either a warning or an alarm state, produces an audible alert, and highlights the affected sensor(s) in the web app.
Users can arm and disarm the system and toggle specific sensors via a PIN-protected interface.
The PostgreSQL database also enables users to view previous alarm and warning triggers.

The frontend and backend continuously communicate through the HiveMQ MQTT broker using a publish-subscribe protocol.

---

## Features

### Authentications and accounts

- **Login system** with error handling for incorrect credentials

- **Sign-up page** with error handling for existing credentials or an email address with an incorrect format.

- **Pop-up authentication** for arming/disarming and sensor toggling that forces the user to enter their PIN before the action is executed.

---

### System state

- **Disarming the system** turns off all alarms and warnings and displays “Disabled” for all sensors in the web app, while still allowing the user to monitor sensor readings on the terminal. Disarming the system requires the user to authenticate with their PIN. The system can be disarmed both on the terminal and through the web app.

- **Arming the system** turns on all the sensors and starts displaying their values in the web app. Any abnormal values will trigger the warning or alarm state. Arming the system requires the user to authenticate with their PIN. The system can be armed both through the web app and by a button on the terminal.

- **Toggling specific sensors** while the system is armed can be done by pressing the checkbox next to the sensor name. When a sensor is deactivated, it will not trigger an alarm, and the specific sensor will display “Disabled” in both the terminal and webapp. Toggling sensors requires the user to authenticate with their PIN. The sensors can be toggled from the web app.

---

### Individual thresholds and Alarm State

- On the settings page, the user can set up **custom thresholds** for the temperature, humidity, and sound sensor. These thresholds only control the warning state.

- The **default thresholds** for the warning state are:
  - Temperature above 40°C or below 10°C
  - Humidity above 60% or below 10%
  - Sound levels above 150 AV (Analog value)

- The **warning state** will cause the speaker connected to the terminal to produce short, fast beeps, the red LED to light up, and the sensor causing the warning to change color on the web app. The warning state can be dismissed by disarming the system or disabling the specific sensor. The warning will self-terminate when the sensor is reading normal values.

- The **thresholds for alarm state** can not be modified; the thresholds are:
  - Flame: Detected
  - Motion: Detected
  - Sound: above 200 AV
  - Temperature: above 50°C or below 5°C
  - Humidity: above 70% or below 5%

- The **alarm state** will cause the speaker connected to the terminal to produce loud, long beeps, the red LED to light up, and the sensor causing the alarm to change color on the web app. The warning state can be dismissed by disarming the system or disabling the specific sensor. The warning will self-terminate when the sensor is reading normal values.

---

### Activity and previous events

- Whenever the system state changes, a sensor's state changes, or a sensor triggers a warning or alarm, the event will be saved in the activity section with a timestamp. The activity section stores the seven most recent activities.

- All the alarm and warning state triggers are also saved in the database and shown in the web app's history.

---

## Technologies used

**Frontend**: Vue 3

**Backend**: C++ (WIO seeed terminal)

**Database**: PostgreSQL

**Messaging Protocol**: HiveMQ (MQTT)

**Version control**: Git, Gitlab

---

## File structure

## Installation

### Steps

---

## Build status

[![pipeline status](https://git.chalmers.se/courses/dit113/2026/group7/system-development-group-7/badges/main/pipeline.svg)](https://git.chalmers.se/courses/dit113/2026/group7/system-development-group-7/-/pipelines)

## Screenshots/Demo

## Contribute

This project is made in an educational setting. Contributions are welcome via pull requests.

---

## License

This project is for academic use. Licensing can be defined if the project is extended or released publicly.

---

## Authors

Systems development | Group 7 | University of Gothenburg | 2026

**Saga Rennemo** - gusrennesa@student.gu.se

**Vera Ek Lundqvist** - guseklunve@student.gu.se

**Milica Mandic** - gusmanmii@student.gu.se

**Zaria Wiskari** - guswisza@student.gu.se

---

## Disclaimer

This project was developed as part of the project course systems development (DIT114) at the University of Gothenburg in 2026.

It is intended for educational purposes only and is not designed for production use. The system should not be relied upon as a primary security solution.

No guarantees are made regarding the reliability, accuracy, or security of the system.
Credentials and sensitive information visible in the codebase are for demonstration purposes only and should never be used in a real environment.

---
