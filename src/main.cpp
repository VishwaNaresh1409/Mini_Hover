/*
 * ESP32 Motor Tester
 * * This sketch tests two DC motors connected to a TB6612FNG motor driver
 * and one servo motor. It cycles through the following sequence:
 * 1. Tests the Inflator Motor: Forward, backward, and speed ramp up/down.
 * 2. Tests the Thrust Motor: Forward, backward, and speed ramp up/down.
 * 3. Tests the Servo Motor: Sweeps from 0 to 180 degrees and back.
 * * The results are printed to the Serial Monitor.
 * * Connections:
 * - ESP32 Pin 2  -> TB6612FNG IN1 (Inflator)
 * - ESP32 Pin 4  -> TB6612FNG IN2 (Inflator)
 * - ESP32 Pin 5  -> TB6612FNG PWM (Inflator)
 * - ESP32 Pin 6  -> TB6612FNG IN1 (Thrust)
 * - ESP32 Pin 8  -> TB6612FNG IN2 (Thrust)
 * - ESP32 Pin 7  -> TB6612FNG PWM (Thrust)
 * - ESP32 Pin 18 -> Servo Signal Pin
 * - ESP32 Pin 19 -> TB6612FNG STBY (Standby)
 * * Make sure to also connect the TB6612FNG VCC to 3.3V or 5V from the ESP32,
 * VM to your motor power supply, and all grounds together.
 */

#include <Arduino.h>
// Include the Servo library for ESP32
#include <ESP32Servo.h>

// Pin Definitions from user
#define INFLATOR_PIN1   2   // TB6612FNG motor driver pin 1 for inflator motor
#define INFLATOR_PIN2   4   // TB6612FNG motor driver pin 2 for inflator motor
#define INFLATOR_PWM    5   // PWM pin for inflator motor speed control

#define THRUST_PIN1     6   // TB6612FNG motor driver pin 1 for thrust motor
#define THRUST_PIN2     8   // TB6612FNG motor driver pin 2 for thrust motor
#define THRUST_PWM      7   // PWM pin for thrust motor speed control

#define SERVO_PIN       18  // Servo control pin for steering
#define STANDBY_PIN     19  // TB6612FNG standby pin

// Create a servo object
Servo steeringServo;

// Function prototypes
void testDCMotor(const char* motorName, int pin1, int pin2, int pwmPin);

void setup() {
  // Start serial communication for debugging
  Serial.begin(115200);
  delay(100); // Short delay to ensure serial port is ready
  Serial.println("Motor Tester Initializing...");

  // Set up DC motor pins as outputs
  pinMode(INFLATOR_PIN1, OUTPUT);
  pinMode(INFLATOR_PIN2, OUTPUT);
  pinMode(INFLATOR_PWM, OUTPUT);
  pinMode(THRUST_PIN1, OUTPUT);
  pinMode(THRUST_PIN2, OUTPUT);
  pinMode(THRUST_PWM, OUTPUT);
  
  // Set up the standby pin and pull it HIGH to enable the motor driver
  pinMode(STANDBY_PIN, OUTPUT);
  digitalWrite(STANDBY_PIN, HIGH);

  // Attach the servo on its pin. The ESP32Servo library will handle
  // allocating the necessary timers and PWM channels automatically.
  // Manually allocating all timers with ESP32PWM::allocateTimer was causing
  // a hang during setup, which resulted in a watchdog timer reset.
  steeringServo.setPeriodHertz(50);    // standard 50 hz servo
  steeringServo.attach(SERVO_PIN, 500, 2400); // Attach servo, specifying pulse width range

  Serial.println("Initialization Complete. Starting test loop.");
}

void loop() {
  // Test the inflator motor
  testDCMotor("Inflator", INFLATOR_PIN1, INFLATOR_PIN2, INFLATOR_PWM);
  
  // Wait before testing the next motor
  delay(2000);

  // Test the thrust motor
  testDCMotor("Thrust", THRUST_PIN1, THRUST_PIN2, THRUST_PWM);
  
  // Wait before testing the servo
  delay(2000);

  // Test the servo motor
  Serial.println("\n--- Testing Servo Motor ---");
  Serial.println("Sweeping from 0 to 180 degrees...");
  for (int pos = 0; pos <= 180; pos += 1) { 
    steeringServo.write(pos); // tell servo to go to position in variable 'pos'
    delay(15);                // waits 15ms for the servo to reach the position
  }

  Serial.println("Sweeping from 180 to 0 degrees...");
  for (int pos = 180; pos >= 0; pos -= 1) { 
    steeringServo.write(pos); // tell servo to go to position in variable 'pos'
    delay(15);                // waits 15ms for the servo to reach the position
  }

  Serial.println("\n--- Test Cycle Complete. Restarting in 5 seconds. ---\n");
  delay(5000);
}

/**
 * @brief A helper function to test a DC motor.
 * * @param motorName A string name for the motor for serial output.
 * @param pin1 The first control pin (IN1) for the motor driver.
 * @param pin2 The second control pin (IN2) for the motor driver.
 * @param pwmPin The PWM speed control pin for the motor.
 */
void testDCMotor(const char* motorName, int pin1, int pin2, int pwmPin) {
  Serial.printf("\n--- Testing %s Motor ---\n", motorName);
  
  // --- FORWARD at full speed ---
  Serial.println("Running FORWARD at full speed...");
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  analogWrite(pwmPin, 255); // Full speed
  delay(2000);

  // --- BRAKE ---
  Serial.println("Braking...");
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  analogWrite(pwmPin, 0);
  delay(1000);

  // --- REVERSE at full speed ---
  Serial.println("Running REVERSE at full speed...");
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, HIGH);
  analogWrite(pwmPin, 255); // Full speed
  delay(2000);

  // --- BRAKE ---
  Serial.println("Braking...");
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  analogWrite(pwmPin, 0);
  delay(1000);

  // --- RAMP UP SPEED ---
  Serial.println("Ramping speed UP (Forward)...");
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  for(int speed = 0; speed <= 255; speed++) {
    analogWrite(pwmPin, speed);
    delay(10);
  }

  // --- RAMP DOWN SPEED ---
  Serial.println("Ramping speed DOWN (Forward)...");
  for(int speed = 255; speed >= 0; speed--) {
    analogWrite(pwmPin, speed);
    delay(10);
  }

  // --- BRAKE to end test ---
  Serial.println("Braking. Test complete for this motor.");
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  analogWrite(pwmPin, 0);
}

