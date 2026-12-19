#include <ESP8266WiFi.h>
#include <Servo.h>

Servo doorServo;
int pos = 0;

// Function to sweep the servo open from 0 to 180 degrees
void sweepServoOpen() {
  for (pos = 0; pos <= 180; pos += 1) {  // Sweep from 0 to 180 degrees
    doorServo.write(pos);
    delay(8);  // Wait for the servo to reach the position
  }
}

// Function to sweep the servo closed from 180 to 0 degrees
void sweepServoClose() {
  for (pos = 180; pos >= 0; pos -= 1) {  // Sweep from 180 back to 0 degrees
    doorServo.write(pos);
    delay(8);  // Wait for the servo to reach the position
  }
}

void setup() {
  Serial.begin(9600);  // Initialize serial communication
  doorServo.attach(D4);  // Attach servo to pin D4 (GPIO2)
  doorServo.write(0);    // Initially close the door
}

void loop() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();  // Remove any whitespace

    if (command == "Open") {
      // Open the door with sweeping motion
      sweepServoOpen();
      delay(5000);  // Keep the door open for 5 seconds

      // Close the door with sweeping motion
      sweepServoClose();

      // Send 'Closed' message back to Jetson Nano
      Serial.println("Closed");
    }
  }
}