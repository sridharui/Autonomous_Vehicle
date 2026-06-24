# Pin map and wiring

This project assumes a simple differential-drive chassis:

- Two motors on the left side wired together as the left drive side
- Two motors on the right side wired together as the right drive side
- One ultrasonic sensor on a servo to scan obstacles
- Four IR sensors to help with line following or track detection
- One buzzer for alerts

## Arduino Uno pin mapping

| Component | Arduino pin | Notes |
|---|---:|---|
| Motor driver ENA | D5 | PWM for left side |
| Motor driver IN1 | D2 | Left direction |
| Motor driver IN2 | D3 | Left direction |
| Motor driver ENB | D6 | PWM for right side |
| Motor driver IN3 | D4 | Right direction |
| Motor driver IN4 | D7 | Right direction |
| Servo signal | D9 | Ultrasonic scanner servo |
| Buzzer | D10 | Active buzzer or piezo |
| Ultrasonic TRIG | D12 | HC-SR04 style sensor |
| Ultrasonic ECHO | D11 | HC-SR04 style sensor |
| IR sensor 1 | A0 | Left outer |
| IR sensor 2 | A1 | Left inner |
| IR sensor 3 | A2 | Right inner |
| IR sensor 4 | A3 | Right outer |

## Motor wiring

If you are using a dual H-bridge driver such as L298N or TB6612FNG:

- Connect the left motors to the left output channel.
- Connect the right motors to the right output channel.
- If the left side moves backward when you command forward, swap the motor wires or invert the direction in code.

## Power wiring

Recommended power layout:

- Battery pack to motor driver power input
- Buck converter or regulator to Arduino 5V input
- All grounds tied together

## Important

- Do not power the motors from the Arduino 5V pin.
- Keep the servo and sensor power on a stable 5V supply.
- If your motor driver cannot handle the total current of 4 motors, use a higher-current driver or split the load across two drivers.

## Sensor notes

### IR sensors

The sketch assumes the IR sensors are active-low, which is common for many line-tracking modules.
If your module outputs HIGH on detection, change `IR_ACTIVE_LOW` to `false` in the sketch.

### Ultrasonic sensor

Use an HC-SR04 or equivalent range sensor mounted on the servo horn.
The servo sweep angles in the code are:

- Center: 90 degrees
- Left: 150 degrees
- Right: 30 degrees
