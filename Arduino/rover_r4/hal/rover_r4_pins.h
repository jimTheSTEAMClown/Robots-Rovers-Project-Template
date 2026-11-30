// hal/rover_r4_pins.h
// ---------------------------------------------------------------------------
// HAL pin NAME declarations for the Arduino UNO R4 WiFi rover.
//
// This file DECLARES that each pin constant exists (extern).
// It does NOT assign values. The values live in pins.cpp.
//
// LEARN: Only driver .cpp files may #include this header.
// LEARN: Never include it from a .h file, from /control, or from the .ino.
//
// To port this project to new hardware:
//   1. Copy the entire /hal directory to the new project
//   2. Edit pins.cpp only
//   3. Every driver works without changes
// ---------------------------------------------------------------------------
#ifndef ROVER_R4_PINS_H
#define ROVER_R4_PINS_H

#include <Arduino.h>   // Provides uint8_t

// Motor driver pins (differential drive)
extern const uint8_t MOTOR_LEFT_PWM;    // PWM speed, left motor
extern const uint8_t MOTOR_LEFT_DIR;    // Direction, left motor
extern const uint8_t MOTOR_RIGHT_PWM;   // PWM speed, right motor
extern const uint8_t MOTOR_RIGHT_DIR;   // Direction, right motor

// Wheel encoder pins (must be interrupt-capable)
extern const uint8_t ENCODER_LEFT_A;
extern const uint8_t ENCODER_RIGHT_A;

// Line sensor pins (analog inputs)
extern const uint8_t LINE_LEFT;
extern const uint8_t LINE_CENTER;
extern const uint8_t LINE_RIGHT;

// Ultrasonic sensor (HC-SR04)
extern const uint8_t SONAR_TRIG;
extern const uint8_t SONAR_ECHO;

// Status LED
extern const uint8_t LED_STATUS;

#endif
