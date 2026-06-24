# Setup and tuning guide

## 1) Mechanical assembly

1. Mount the 4 motors on the chassis.
2. Connect the left motors to the left motor driver output.
3. Connect the right motors to the right motor driver output.
4. Mount the ultrasonic sensor on the servo horn.
5. Mount the IR sensors near the front underside of the vehicle if you are using line tracking.
6. Mount the buzzer where it can be heard clearly.

## 2) Suggested extra components

To make the project reliable, these extra parts are highly recommended:

- 5V buck converter for Arduino and sensors
- Battery pack sized for the motors
- Main power switch
- Fuse or protected battery output
- Capacitors near the motor driver if the supply is noisy
- Jumper wires and screw terminals

## 3) Upload procedure

1. Open `arduino/auto_vehicle.ino` in the Arduino IDE.
2. Select **Arduino Uno** as the board.
3. Select the correct COM port.
4. Upload the sketch.
5. Open Serial Monitor at `115200` baud.

## 4) First test

Test in this order:

1. Power the Arduino only.
2. Confirm the servo centers at startup.
3. Confirm the buzzer beeps once.
4. Lift the wheels off the ground.
5. Verify forward, reverse, left, and right motor behavior.
6. Bring the ultrasonic sensor near a wall and check obstacle detection.
7. Place the vehicle on a line or track and verify IR sensor response.

## 5) Tuning values

Open the sketch and adjust these values if needed:

- `BASE_SPEED` — normal cruise speed
- `TURN_SPEED` — turning speed
- `SEARCH_SPEED` — slow fallback speed when the line is lost
- `OBSTACLE_STOP_CM` — stop distance before an obstacle
- `OBSTACLE_CLEAR_CM` — slow-down zone before an obstacle
- `SERVO_SETTLE_MS` — servo wait time before reading distance

## 6) Calibration tips

### Motor direction

If a side drives the wrong way:

- Swap that side's motor wires, or
- Reverse the direction logic in `setMotorRaw()`

### IR sensors

If the vehicle reacts backward to the track line:

- Flip `IR_ACTIVE_LOW` between `true` and `false`

### Ultrasonic scanner

If obstacle scanning is too slow:

- Reduce `SERVO_SETTLE_MS` a little

If the readings are unstable:

- Increase `SERVO_SETTLE_MS`
- Make sure the sensor is rigidly mounted

## 7) Operating logic

The code uses this order:

1. Read the ultrasonic sensor at the center.
2. If an obstacle is close, stop and scan left/right.
3. If no obstacle is close, follow the line using the 4 IR sensors.
4. If the line is lost, move slowly to search for it.

## 8) What to add later

If you want a more advanced version, you can add:

- Wheel encoders
- GPS
- IMU
- ROS bridge
- Smartphone control
- More powerful motor driver
