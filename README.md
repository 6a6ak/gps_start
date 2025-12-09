# ESP8266 GPS Status Monitor

This project demonstrates how to use an ESP8266 microcontroller to read and display GPS data using the TinyGPS++ library and a serial GPS module.

## Wiring Diagram

![ESP8266 GPS Wiring](ESP8266_GPS.PNG)

## Features
- Displays satellite count, HDOP (signal quality), fix status
- Shows latitude, longitude, altitude, speed
- Prints date and time from GPS
- Compatible with ESP8266 Core 3.1.2

## Hardware Wiring
- **GPS TX** → D2 (ESP RX)
- **GPS RX** → D1 (ESP TX)

## Required Libraries
- [TinyGPS++](https://github.com/mikalhart/TinyGPSPlus)
- [SoftwareSerial](https://www.arduino.cc/en/Reference/softwareSerial)

## Usage
1. Connect the GPS module to the ESP8266 as described above.
2. Upload `gps_start.ino` to your ESP8266 using the Arduino IDE.
3. Open the Serial Monitor at 115200 baud to view GPS status updates every second.

## Output Example
```
--------------- GPS STATUS ---------------
Satellites: 7
HDOP (quality): 1.2
Fix: YES
Location: 35.6892, 51.3890
Altitude: 1200 m
Speed: 0.0 km/h
Date: 2025/12/07
Time: 14:23:45
------------------------------------------
```

## Notes
- Make sure your GPS module is powered and has a clear view of the sky for best results.
- If you see "No data" or "Not available", the GPS may not have a fix yet.

## License
This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
