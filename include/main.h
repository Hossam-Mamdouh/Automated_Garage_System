#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h> // Arduino core library for basic functions
#include <NewPing.h> // Ultrasonic sensor library
#include <Servo.h>   // Servo motor control library

// Pin definitions for hardware connections
#define Echo_Pin 29    // Ultrasonic sensor echo pin (receives signal)
#define Trig_Pin 30    // Ultrasonic sensor trigger pin (sends signal)
#define Red_LED 31     // Red LED pin (indicates door activity/warning)
#define Green_LED 32   // Green LED pin (indicates system ready)
#define Open_Button 33 // Manual door open button pin
#define Rain_Sensor 34 // Rain detection sensor pin
#define Buzzer 35      // Buzzer pin for rain alert
#define Servo_Pin 5    // Servo motor control pin for door mechanism

// Constants
// Maximum detection distance in cm for ultrasonic sensor
#define MAX_DISTANCE 20

// Global variables (extern declarations for sharing across files)
extern Servo Door_Servo;   // Servo object to control garage door
extern int Position;       // Current servo position (0-90 degrees)
extern NewPing Ultrasonic; // Ultrasonic sensor object for distance measurement
extern float Distance;     // Current measured distance in cm
extern byte Counter;       // Counter to prevent repeated door operations

// Function prototypes
void Get_Distance(void);   // Measure distance using ultrasonic sensor
void Check_Distance(void); // Check if object is within range and control door
void Check_Button(void);   // Handle manual door open button press
void Check_Rain(void);     // Monitor rain sensor and activate buzzer
void Open_Door(void);      // Open the garage door (0° to 90°)
void Close_Door(void);     // Close the garage door (90° to 0°)

#endif // MAIN_H