# Smart Chair: IoT-Based Posture Monitoring System

## 1. Overview

Smart Chair is an IoT-based project developed using the ESP32 Dev Module to encourage healthy sitting habits through real-time posture monitoring. The system uses an accelerometer to detect the user's sitting posture and a Force Sensitive Resistor (FSR) to determine whether the chair is occupied. Based on the sensor readings, it provides instant visual and audio feedback using an RGB LED and buzzer.

The project also integrates with Sinric Pro, enabling real-time mobile notifications and Alexa voice reminders for posture correction and hydration.

## 2. Features

- Real-time posture detection using an analog accelerometer.
- User presence detection using a Force Sensitive Resistor (FSR).
- RGB LED indication for good and bad posture.
- Buzzer alerts for incorrect sitting posture.
- Mobile notifications through Sinric Pro.
- Alexa voice reminders for posture correction and hydration.

## 3. Hardware Used

- ESP32 Dev Module
- Analog Accelerometer
- Force Sensitive Resistor (FSR)
- RGB LED
- Buzzer
- Jumper Wires
- USB Power Supply

## 4. Software Used

- Arduino IDE
- C++
- ESP32 Board Package
- Sinric Pro
- Wi-Fi

## 5. Working

1. The accelerometer continuously monitors the user's sitting posture.
2. The Force Sensitive Resistor detects whether the chair is occupied.
3. When the user's posture is within the predefined threshold, the RGB LED glows green.
4. If poor posture is detected, the RGB LED turns red and the buzzer is activated.
5. Mobile notifications are sent through Sinric Pro.
6. Alexa provides voice reminders such as posture correction and hydration reminders.

## 6. Project Images

### Good Posture

![Good Posture](images/good_posture.jpg)

### Bad Posture

![Bad Posture](images/bad_posture.jpg)

### Mobile Notifications

![Mobile Alerts](images/mobile_alerts.jpg)

## 7. Future Improvements

- Mobile application for posture history and analytics.
- Cloud-based data logging.
- Machine learning-based personalized posture detection.
- Rechargeable battery-powered operation.
- Web dashboard for monitoring posture statistics.

## 8. Authors

- Aditya Singh
- Pavan Kumar T