# Project notes

This project is a new Arduino-focused build derived from the idea in `ros_autonomous_car-master`, but adapted for your hardware list.

## What changed from the ROS project

- Removed ROS dependencies
- Removed TF, map, and navigation stack requirements
- Replaced ROS teleop and odometry with direct Arduino control logic
- Added support for one servo-mounted ultrasonic sensor and 4 IR sensors
- Added servo scanning and buzzer alerts

## Hardware assumptions

- Arduino Uno controls the vehicle directly
- Motor driver can run 4 motors or 2 grouped sides
- Sensors use digital or simple trigger/echo wiring

## Expansion note

If you later want multiple ultrasonic sensors at once, plan for an Arduino Mega, an ultrasonic multiplexer, or a second controller.

## What you should verify before wiring

- Exact motor driver model
- Whether your ultrasonic sensors are 5V HC-SR04 units
- IR sensor output polarity
- Whether your servo needs an external supply
- Battery voltage and current capability
