# Wiring guide

## Core idea

This build is designed around an Arduino Uno, 4 IR sensors, one servo-mounted ultrasonic sensor, a buzzer, and a motor driver that can control the left and right drive sides of the vehicle.

## Suggested pin map

### Ultrasonic sensor

- Trigger: A0
- Echo: A1
- Mount it on the servo horn so it can scan left, center, and right.

### Servo

- Signal: D9
- Power: 5V external preferred
- Ground: common ground with Arduino

### Buzzer

- Signal: D10
- Other pin: GND

### IR sensors

- Left outer: A2
- Left inner: A3
- Right inner: A4
- Right outer: A5

### Motor driver

- ENA: D5
- IN1: D2
- IN2: D3
- ENB: D6
- IN3: D4
- IN4: D7

## Important notes

- All grounds must be connected together.
- Do not power motors directly from the Arduino Uno.
- Use a separate battery for the motors.
- Use a buck converter or stable 5V supply for the Uno and servo if needed.
- If you later want 4 ultrasonic sensors at the same time, move to an Arduino Mega or add external hardware, because the Uno is better suited to the single-sensor scanning version.

## Safer recommended extra components

- 5V buck converter
- Main switch
- Fuse or resettable polyfuse
- Capacitor near the motor driver supply
- External 5V regulator for servo
- Jumper wires and screw terminals

## If you want a cleaner production build

Consider adding:

- Wheel encoders
- An ESP32 or Raspberry Pi if you later want Wi-Fi telemetry
- A dedicated IMU if you want heading correction
- A proper chassis-mounted power board
