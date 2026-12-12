# Automated Garage System

An Arduino-based automated garage door system with ultrasonic sensing, manual control, rain detection, and LED status indicators.

## Features

- **Automatic Door Control**: Opens and closes garage door based on ultrasonic sensor detection
- **Manual Control**: Push button for manual door operation
- **Rain Detection**: Audible alert system when rain is detected
- **Visual Status Indicators**: LED indicators for system status
- **Serial Monitoring**: Real-time distance measurements and system feedback

## Hardware Requirements

### Components
- Arduino Mega 2560 
- Servo Motor (for door mechanism)
- Ultrasonic Sensor (HC-SR04)
- Push Button (normally open)
- Rain Sensor
- Buzzer (piezo or active)
- 2x LEDs (Red and Green)
- 2x 220Ω Resistors (for LEDs)
- Breadboard and jumper wires

### Pin Connections

|      Component     | Arduino Pin |               Description                   |
|--------------------|-------------|---------------------------------------------|
| Ultrasonic Echo    |     29      | Receives reflected ultrasonic pulse         |
| Ultrasonic Trigger |     30      | Sends ultrasonic pulse                      |
| Red LED            |     31      | Status indicator (door activity/busy)       |
| Green LED          |     32      | Status indicator (system ready)             |
| Push Button        |     33      | Manual door control (with internal pull-up) |
| Rain Sensor        |     34      | Rain detection input                        |
| Buzzer             |     35      | Rain alert output                           |
| Servo Motor        |     5       | PWM control for door mechanism              |

## Schematic Diagram

![Automated Garage System schematic](Schematic_Diagram/Automated_Garage_System.jpg)

## Software Dependencies

The project uses PlatformIO with the following libraries:
- `teckel12/NewPing@^1.9.7` - Ultrasonic sensor library
- `arduino-libraries/Servo@^1.2.1` - Servo motor control

## Installation

### Prerequisites
- [PlatformIO](https://platformio.org/) installed in VS Code or as CLI
- Arduino Mega 2560

### Steps
1. Clone or download this repository
2. Open the project in PlatformIO
3. Connect your Arduino board via USB
4. Build and upload the code:
   ```bash
   platformio run --target upload
   ```

## Operation

### Automatic Mode
1. System continuously monitors distance using ultrasonic sensor
2. When an object (vehicle) is detected within 20cm:
   - Door opens automatically
   - System waits for vehicle to pass through
   - Door closes automatically
   - Red LED indicates door activity
   - System enters cooldown mode to prevent repeated operations

### Manual Mode
1. Press the manual control button
2. Door opens immediately
3. System waits for vehicle to enter garage
4. System waits for vehicle to be fully inside
5. Door closes automatically
6. System returns to ready state (green LED)

### Rain Detection
- When rain is detected, buzzer activates as an alert
- Buzzer remains active as long as rain is detected
- No interference with door operation

## Status Indicators

| LED State | System Status |
|-----------|---------------|
| Green ON, Red OFF | System ready for operation |
| Green OFF, Red ON | Door operation in progress/cooldown |

## Configuration

### Distance Sensitivity
Modify the `MAX_DISTANCE` constant in `include/main.h` to change detection range:
```cpp
#define MAX_DISTANCE 20  // Detection distance in centimeters
```

### Servo Speed
Adjust the delay in `Open_Door()` and `Close_Door()` functions in `src/main.cpp`:
```cpp
delay(15);  // Milliseconds per degree (lower = faster movement)
```

## Serial Monitor

Connect to serial monitor at 9600 baud to view:
- System startup message
- Real-time distance measurements
- Door operation status
- Button press events

## File Structure

```
├── platformio.ini          # PlatformIO configuration
├── README                  # This documentation
├── include/
│   └── main.h             # Header file with declarations
└── src/
    └── main.cpp           # Main program implementation
```

## Troubleshooting

### Common Issues

**Door doesn't respond to sensor:**
- Check ultrasonic sensor connections (Trig pin 30, Echo pin 29)
- Verify sensor is facing the correct direction
- Check serial monitor for distance readings

**Servo not moving:**
- Verify servo connection to pin 5
- Ensure adequate power supply for servo
- Check servo is properly attached in setup()

**LEDs not working:**
- Check LED polarity (long leg = positive)
- Verify 220Ω resistors are connected
- Confirm pin connections (Red: 31, Green: 32)

**Rain sensor not working:**
- Check sensor connection to pin 34
- Test sensor functionality with serial monitor
- Ensure proper sensor calibration

## Author
Hossam Mamdouh
## License

This project is open source and available under the MIT License.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.