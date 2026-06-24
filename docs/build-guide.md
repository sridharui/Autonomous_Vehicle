# Build guide

## 1. Build the chassis

Mount the motors and wheels on the chassis first. Secure the motor driver, Arduino Uno, battery pack, servo, ultrasonic sensors, buzzer, and IR sensors.

## 2. Wire power correctly

- Connect motor battery to the motor driver power input.
- Connect Arduino to regulated 5V.
- Connect servo to a stable 5V supply if possible.
- Tie every ground together.

## 3. Wire sensors

- Put the front ultrasonic sensor at the front of the robot.
- Put the left and right ultrasonic sensors on the sides.
- Mount the rear ultrasonic sensor at the back.
- Mount the servo on the front or top so it can sweep the main ultrasonic sensor.
- Install the IR sensors near the underside of the chassis if you are line following.

## 4. Upload the code

Open `arduino/auto_vehicle.ino` in the Arduino IDE, select Arduino Uno, then upload.

## 5. Test in this order

### Sensor test

- Watch serial output if you add debug prints.
- Verify the main ultrasonic sensor returns reasonable distances.
- Check the IR sensors by moving black and white surfaces under them.
- Confirm the servo sweeps left and right.
- Confirm the buzzer sounds.

### Motor test

- Lift the chassis off the ground.
- Check forward, reverse, left turn, and right turn.
- If a motor moves backward, swap that motor’s direction wires in the driver or invert the logic in the sketch.

## 6. Calibrate

Tune these values inside the sketch:

- obstacle threshold
- forward speed
- turn speed
- reverse speed
- servo sweep angles

## 7. Common problems

- **Servo resets Arduino**: use separate 5V supply and common ground.
- **Ultrasonic readings are noisy**: move wires away from motor wires.
- **Motors are weak**: your battery may be too small.
- **IR sensors always read active**: invert the sensor logic or adjust sensor height.
- **Arduino reboots when motors start**: power noise is too high; add a capacitor and separate supply.

## 8. Suggested next improvements

- Add serial debugging menu
- Add manual/auto mode switch
- Add obstacle logging
- Add PID line following using the IR sensors
- Add additional ultrasonic sensors only if you move to a board with more pins or use external multiplexing
