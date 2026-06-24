# Auto Vehicle

A standalone Arduino Uno autonomous vehicle project adapted from the original ROS-based rover idea.

This version is built around the components you listed:

- Arduino Uno
- 4 DC motors
- Motor driver
- 4 IR sensors
- Ultrasonic sensor
- Servo motor for ultrasonic scanning
- Buzzer

## What this project does

- Drives a 4-motor differential vehicle
- Follows a line or track using 4 IR sensors
- Detects obstacles with an ultrasonic sensor mounted on a servo
- Scans left and right when an obstacle is detected
- Uses the buzzer for obstacle alerts

## Folder layout

- `arduino/auto_vehicle.ino` — main Arduino sketch
- `docs/pin_map.md` — wiring and pin assignments
- `docs/tuning.md` — setup, calibration, and testing guide
- `docs/project_analysis.md` — summary of the original ROS project and what changed here
- `docs/wiring-guide.md` — detailed wiring notes
- `docs/parts-list.md` — recommended parts and extras
- `docs/build-guide.md` — assembly and test steps

## Quick start

1. Wire the parts according to `docs/pin_map.md`.
2. Open `arduino/auto_vehicle.ino` in the Arduino IDE.
3. Install the built-in `Servo` library if needed.
4. Upload to the Arduino Uno.
5. Open the Serial Monitor at `115200` baud.
6. Test movement with the wheels lifted first.

## Required extra parts

If you do not already have them, you will also need:

- Battery pack for motors
- 5V regulator or buck converter for Arduino and sensors
- Common ground between motor supply and Arduino
- Jumper wires
- Chassis and mounting hardware

If you want to expand the vehicle to use multiple ultrasonic sensors at once, add an Arduino Mega or an ultrasonic sensor multiplexer. On an Uno, the servo-mounted single ultrasonic sensor is the cleanest fit.

## Important note on motor driver choice

If your 4 motors are small and lightweight, you may be able to drive them as left/right pairs from a dual H-bridge board.
If each motor draws significant current, use a driver rated for the total load. A stronger driver is often safer than pushing a small one past its limit.

## How the control logic works

Priority order:

1. Obstacle avoidance from ultrasonic sensor
2. Line following from 4 IR sensors
3. Slow search / cruise when no line is detected

## Tuning tips

- Increase `OBSTACLE_STOP_CM` if the vehicle gets too close to objects.
- Adjust `BASE_SPEED` for your motor speed and battery.
- Flip motor direction constants if forward/reverse is swapped.
- Adjust `IR_ACTIVE_LOW` if your IR module outputs HIGH on detection.

## Original project connection

The old ROS stack used:

- `teleop.py` to convert joystick input to velocity commands
- `odom.py` to estimate pose from encoder and yaw data
- `sonar_to_laser.py` to convert ultrasonic measurements into ROS scan data
- `laser_to_occupancy_grid.py` to build a map

That design is useful for a ROS rover with encoder/IMU feedback.
This new folder is a simpler Arduino-first version tailored to the hardware you listed.

## Safety

Test with the wheels off the ground first.
Use a fuse or protected battery pack.
Do not power the motors directly from the Arduino 5V pin.
