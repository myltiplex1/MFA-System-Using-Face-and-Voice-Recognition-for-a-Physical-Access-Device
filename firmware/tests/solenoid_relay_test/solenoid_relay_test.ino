#define RELAY_PIN  2 // GPIO2, labelled D4 on a NodeMCU board

void setup() {
  Serial.begin(9600);                // initialize serial communication
  pinMode(RELAY_PIN, OUTPUT);        // set ESP8266 pin to output mode

  digitalWrite(RELAY_PIN, HIGH);     // start with the solenoid locked
}

void loop() {
  Serial.println("Activating solenoid...");
  digitalWrite(RELAY_PIN, LOW);      // activate the solenoid (unlock)
  delay(10000);                      // keep the solenoid unlocked for 10 seconds

  Serial.println("Deactivating solenoid...");
  digitalWrite(RELAY_PIN, HIGH);     // deactivate the solenoid (lock)
  delay(10000);                      // wait 10 seconds before the next cycle
}
