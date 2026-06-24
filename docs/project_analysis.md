# Analysis of the original ROS project

This document summarizes the existing `ros_autonomous_car-master` project and explains how the new `Auto Vehicle` folder differs.

## Existing files

### `README.md`

The original README describes a low-cost ROS-powered autonomous car project.
Its main topics are:

- Arduino-like hardware
- ROS integration
- Cheap RC car components
- Basic mapping and navigation

### `package.xml` and `CMakeLists.txt`

These define a ROS package named `car_arduino`.
The declared dependencies are:

- `geometry_msgs`
- `joy`
- `roscpp`
- `rospy`
- `sensor_msgs`
- `std_msgs`

That means the original project expects a ROS workspace and catkin build system.

### `src/teleop.py`

This node listens to joystick input from `/joy` and publishes velocity commands on `/car/cmd_vel`.
It is a teleoperation bridge between a gamepad and the robot.

### `src/odom.py`

This node estimates robot pose using encoder and yaw data from the Arduino.
It publishes TF transforms for the base link.

### `src/sonar_to_laser.py`

This node converts a sonar reading into ROS `Range` and `LaserScan` messages.
That makes the ultrasonic sensor easier to use with ROS mapping tools.

### `src/laser_to_occupancy_grid.py`

This node builds an occupancy grid map from pose and sonar data.
It is mapping, not full SLAM.

### Launch files

- `car_bringup.launch` starts serial communication, static transforms, teleop, odometry, and sonar conversion.
- `car_mapping.launch` starts occupancy-grid publishing.
- `car_navigation.launch` launches `move_base` with costmap settings.

### Configuration files

The YAML files under `cfg/` define costmap and planner parameters for ROS navigation.

### `sketch/car.ino`

The Arduino sketch is for a different sensor set than the one you listed.
It includes:

- rosserial publishing
- motor control
- encoder support
- IMU support
- sonar range reading

## Why a new folder was needed

Your current hardware list is different:

- Arduino Uno
- 4 IR sensors
- servo-mounted ultrasonic sensor
- buzzer
- 4 motors
- motor driver

The old ROS sketch expects encoders and IMU data, which are not part of your new component list.
So the new `Auto Vehicle` folder focuses on direct Arduino control first, which is the cleanest way to get the car moving reliably.

## Design choice in the new folder

The new project uses:

- ultrasonic obstacle avoidance
- servo scanning
- 4 IR sensor line following
- buzzer alerts
- differential-drive motor control

This is a practical foundation that you can later expand into ROS if you want.
