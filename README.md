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
## Components

![image info](files/images/system_architecture.drawio.png)

## Hardware 

[Detailed hardware wiki page](https://git.chalmers.se/courses/dit113/2026/group7/system-development-group-7/-/wikis/System-Usage-and-SetUp-Guides/List-of-sensors-and-components)

1. Wio Terminal
2. PIR Motion Sensor
3. Flame Sensor
4. Loudness Sensor
5. Temperature and Humidity Sensor
6. Grove Chainable RBG LED
7. Speaker (Buzzer)
8. WIO Chassis Battery


## File structure
```
root
├── arduino
│ ├── bin
│ ├── arduino.ino
│ ├── alarm_system.cpp / alarm_system.h
│ ├── config.cpp / config.h
│ ├── display_manager.cpp / display_manager.h
│ ├── mqtt_handler.cpp / mqtt_handler.h
│ ├── sensors.cpp / sensors.h
│ └── wifi_manager.cpp / wifi_manager.h
│
├── database
│
├── files
│ └── images
│ └── system_architecture_diagram.png
│
├── frontend
│ ├── img
│ └── src
│ ├── pages
│ │ ├── components
│ │ │ ├── AlarmControl.vue
│ │ │ └── EventHistory.vue
│ │ ├── Home.vue
│ │ ├── LogIn.vue
│ │ ├── Settings.vue
│ │ └── SignUp.vue
│ ├── router
│ ├── stores
│ ├── App.vue
│ └── main.js
│
├── .gitignore
├── .gitlab-ci.yml
├── README.md
├── package.json
├── package-lock.json
└── setup-build-env.sh
```

## Installation and System Usage

**Prerequisites**
Before getting started, make sure you have the following installed:

Node.js (comes with npm)
Visual Studio Code
Arduino IDE

**Frontend (Vue)**

1. Install dependencies
   Recommended: install the Vue VS Code extension.
   Navigate to the frontend directory and install packages:
   cd frontend
   npm install
   npm install mqtt
2. Run the development server
   npm run dev
   Then open the local URL printed in your terminal (e.g. http://localhost:5173).

**Wio Terminal Setup**

1. Configure Arduino IDE
   Open Arduino IDE, then go to File → Preferences.
   In the Additional Boards Manager URLs field, paste:
   https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
2. Install the Seeed SAMD board package
   Go to Tools → Board → Boards Manager, search for Seeed SAMD Boards, and install it.
3. Install required libraries
   Go to Sketch → Include Library → Manage Libraries and install the libraries as written in the wiki:
   (https://git.chalmers.se/courses/dit113/2026/group7/system-development-group-7/-/wikis/System-Usage-and-SetUp-Guides/Frontend,-Backend-and-Wio-Terminal-SetUp-guide)

**In order to connect the WIO terminal to WIFI, make sure you edit the SSID and password variables in arduino/config.cpp using your own HOTSPOT with "maximize compatibility" turned on on Apple devices."**

## CI pipeline

### Build Arduino
Building the arduino component is done using a docker runner with a Linux platform and Ubuntu image. Together they have the built in Advanced Package Tool (APT), which installs, updates and manages software packages in a shell script. Moving to the arduino directory the yml file downloads all used libraries that are not included in the Seeeduino:samd board, which is compiled last. 
If building onto Seeed Arduino further, and installing additional libraries, they need to be downloaded in .gitlab-ci.yml for the file to compile. Do this by adding the line "- arduino-cli lib install <library-name>" below current installations in build-arduino -> script.

### Build application
Building the application is not as extensive as the hardware. It uses a Node image, which is what Vue is built on top of. Before installing npm through npm ci, which is used for automated environments, the path is directed to the frontend folder. The script runs npm run build, which converts the code to executable in Node.js or browser.

### Other components
For continued development these two components will be sufficient for any new code regarding Vue, Node and Arduino. If adding other components to the system, they will need to be built separately in the .gitlab-ci.yml file.

## Build status

[![pipeline status](https://git.chalmers.se/courses/dit113/2026/group7/system-development-group-7/badges/main/pipeline.svg)](https://git.chalmers.se/courses/dit113/2026/group7/system-development-group-7/-/pipelines)

## Link to the Demo
https://youtu.be/kTm6EVDPwNc

## Contributions

### Vera Ek Lundqvist

#### Frontend
```
Created changeable colors in home page for each sensor determined by abnormal values
Create error messaging for stale values
Created settings page
Make warning thresholds into a user interaction by PIN input in pop up window
Make stale limit value into a user interaction by PIN input in pop up window
```
#### Backend and MQTT

Connect the warning thresholds and stale limit back to Arduino terminal through mqtt topic, making it work on same conditions as forontend

#### Continuous integration
```
Created the .gitlab-ci.yml file setting up the enitire pipeline build for arduino and webapp
Consistently worked with continuous deployment making sure no new code breaks existing features
```
#### Documentation
```
Created templates for issue creation (feature, bug, task)
Created template for merge request (default)
Created guideline for merge request (including issue creation, branches & commits (later refined by Zaria))
```
### Zaria Wiskari

#### Documentation
```
Organisation of it
Sprint plan template
Sprint review template
Sprint retro template
Branch creation
Issue creation
Definition of Done
Merge Request (Vera created it, I just refined it)
In-charge of release
```
#### Alarm logic

Hardcoded the differences between Normal, Warning, and Alarm logic for the different sensors
Made the system be able to disarm/arm itself from the WIO A button (top right), which is connected to the UI and arms/disarms if pressed on (vice versa)

### Saga Rennemo

#### Authentication & User Management
```
Login and sign-up pages
Household system for shared settings between users
```
#### Alarm Control & MQTT Communication
```
Alarm control section of the home page
PIN authentication for arming/disarming and sensor toggling
MQTT topics for sensor and system state commands from the frontend
Arduino code updates for conditional alarm and warning states
'Disabled' display for the web app and Wio Terminal when sensors are turned off
```
#### State Management & Database Integration
```
Initial Pinia and localStorage state management
Refactored system state from Pinia to PostgreSQL database
Backend API endpoints for settings, sensors, authentication and event logging
```
#### Documentation
```
Project README description, features, technologies used, disclaimer
Issue creation
```
### Milica Mandić

#### Arduino & sensors
```
Connecting all sensors to the WIO terminal and refining the sensor connection throughout the project based on teams needs
Base arduino.ino code for all sensors and triggers
Basic warning and alarm logic
MQTT connecting/WIFI integration and creating topics for sending sensor data from WIO terminal to the frontend
Wrote code and set up the new chainable RGB LED
Error handling for:

1. MQTT reconnecting and error messages on the WIO terminal
2. WIFI reconnecting and connection check on the WIO terminal
3. MQTT and WIFI stale data check for FRONTEND with different error messages based on priority
```
#### Frontend
```
Coding HTML, CSS and designing the home.vue front page
Vue framework setup to the system with initial code push
```
#### Database
```
Implementing the cloud-based database
Creating the Event table
Frontend and Backend code for saving the sensor-trigger data to the database and displaying it on the frontend.
```
#### File structure

Structuring + refactoring frontend and backend code within smaller-more concise files.

#### Documentation
```
Frontend, backend and sensor connection guide and database connection guide.
Contributed with Zaria on Sprint2 plan and with the rest of the team on the ReadMe.
```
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
