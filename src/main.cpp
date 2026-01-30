#include "main.h" // Include header file with declarations

// Global variable definitions (actual instantiations of extern variables from
// header)
Servo Door_Servo; // Servo motor object for controlling garage door
int Position = 0; // Current servo position (0-90 degrees)

// Ultrasonic sensor object for distance measurement
NewPing Ultrasonic(Trig_Pin, Echo_Pin, MAX_DISTANCE);
float Distance;   // Stores current distance measurement in cm
byte Counter = 0; // Prevents repeated door operations (0=ready, 1=busy)

void setup() {
  Serial.begin(9600);         // Initialize serial communication at 9600 baud
  Serial.println("Welcome!"); // Send welcome message to serial monitor

  // Configure ultrasonic sensor pins
  pinMode(Trig_Pin, OUTPUT); // Set trigger pin as output
  pinMode(Echo_Pin, INPUT);  // Set echo pin as input (receives reflected pulse)
  pinMode(Open_Button, INPUT_PULLUP); // Set button pin  as input
  Door_Servo.attach(Servo_Pin);       // Attach servo to control pin
  Door_Servo.write(0); // Set servo to closed position (0 degrees)

  // Configure rain sensor and buzzer
  pinMode(Rain_Sensor, INPUT); // Set rain sensor pin as input
  pinMode(Buzzer, OUTPUT);     // Set buzzer pin as output
  digitalWrite(Buzzer, LOW);   // Turn off buzzer initially

  // Configure LED indicators
  pinMode(Red_LED, OUTPUT);      // Set red LED pin as output
  pinMode(Green_LED, OUTPUT);    // Set green LED pin as output
  digitalWrite(Red_LED, LOW);    // Turn off red LED initially
  digitalWrite(Green_LED, HIGH); // Turn on green LED to show system is ready
}

void loop() {
  Get_Distance();   // Measure distance using ultrasonic sensor
  Check_Distance(); // Check if object detected and control automatic door
  Check_Button();   // Check for manual button press
  Check_Rain();     // Monitor rain sensor and control buzzer
}

/**
 * @brief Measure distance using ultrasonic sensor and print to serial monitor
 * @param None
 * @return None
 */
void Get_Distance(void) {
  Distance = Ultrasonic.ping_cm(); // Get distance measurement in centimeters
  Serial.print("Distance = ");     // Print label to serial monitor
  Serial.print(Distance);          // Print the actual distance value
  Serial.println(" cm");           // Print unit and newline
  delay(50);                       // Small delay for sensor stability
}

/**
 * @brief Check distance and control automatic door operation
 * @param None
 * @return None
 */
void Check_Distance(void) {
  if (Distance < MAX_DISTANCE) { // If object is within detection range
    if (Counter == 0) {          // And system is ready (not busy)
      Open_Door();               // Open the garage door
      // Wait while car is still there
      while (Ultrasonic.ping_cm() < MAX_DISTANCE) {
        delay(100); // Check every 100ms
      }
      Close_Door();                 // Close door when object is gone
      digitalWrite(Red_LED, HIGH);  // Turn on red LED (system busy)
      digitalWrite(Green_LED, LOW); // Turn off green LED
      Counter = 1; // Set counter to prevent repeated operations
    }
  }
}

/**
 * @brief Check for manual button press to open door
 * @param None
 * @return None
 */
void Check_Button(void) {
  // If manual button is pressed (LOW due to pull-up)
  if (digitalRead(Open_Button) == LOW) {
    Serial.println("Button is pressed!"); // Log button press

    while (digitalRead(Open_Button) == LOW) // Wait for button release
      ; // (debouncing - wait for button to be released)

    Open_Door(); // Open the garage door manually
    // Wait for car to enter garage
    while (Ultrasonic.ping_cm() >= MAX_DISTANCE) {
      delay(100); // Check every 100ms
    }
    // Wait for car to be fully inside
    while (Ultrasonic.ping_cm() < MAX_DISTANCE) {
      delay(100); // Check every 100ms
    }
    Close_Door();                  // Close the door
    digitalWrite(Red_LED, LOW);    // Turn off red LED
    digitalWrite(Green_LED, HIGH); // Turn on green LED (system ready)
    Counter = 0; // Reset counter (system ready for next operation)
  }
}

/**
 * @brief Monitor rain sensor and activate buzzer if rain is detected
 * @param None
 * @return None
 */
void Check_Rain(void) {
  // If rain is detected (LOW signal from rain sensor)
  if (digitalRead(Rain_Sensor) == LOW) {
    digitalWrite(Buzzer, HIGH); // Turn on buzzer to alert about rain
  } else {                      // If no rain detected
    digitalWrite(Buzzer, LOW);  // Turn off buzzer
  }
}

/**
 * @brief Open the garage door by moving servo from 0° to 90°
 * @param None
 * @return None
 */
void Open_Door(void) {
  Serial.println("Opening..."); // Log door opening action (fixed typo)
  // Gradually move servo from 0 degrees to 90 degrees to open the door
  for (Position = 0; Position <= 90; Position++) {
    // Increment position by 1 degree each step
    // Send position command to servo motor
    Door_Servo.write(Position); // Move servo to current position
    // Wait for servo to reach position (15ms per degree for smooth motion)
    delay(15); // Delay allows servo time to move
  }
}

/**
 * @brief Close the garage door by moving servo from 90° to 0°
 * @param None
 * @return None
 */
void Close_Door(void) {
  Serial.println("Closing..."); // Log door closing action
  // Gradually move servo from 90 degrees to 0 degrees to close the door
  for (Position = 90; Position >= 0; Position--) {
    // Decrement position by 1 degree each step
    // Send position command to servo motor
    Door_Servo.write(Position); // Move servo to current position
    // Wait for servo to reach position (15ms per degree for smooth motion)
    delay(15); // Delay allows servo time to move
  }
}