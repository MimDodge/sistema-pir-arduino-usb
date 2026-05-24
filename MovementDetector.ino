const int PIR_PIN = 2; // Central pin of the sensor connected to Digital Pin 2
const int LED_PIN = 3; // Yellow wire connected to Digital Pin 3

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT); // Configure the LED pin as an output
  
  // Turn off the LED during initialization
  digitalWrite(LED_PIN, LOW); 
  
  Serial.println("--- Waiting 15 seconds for sensor calibration ---");
  delay(15000); 
  Serial.println("Sensor ready. Move your hand in front of it.");
}

void loop() {
  int sensorState = digitalRead(PIR_PIN);
  
  if (sensorState == HIGH) {
    Serial.println("MOTION DETECTED!");
    digitalWrite(LED_PIN, HIGH); // Turn on the physical LED on Pin 3
    delay(2000);                 // Keep it on for 2 seconds
  } else {
    Serial.println("Everything is quiet...");
    digitalWrite(LED_PIN, LOW);  // Turn off the LED when no motion is detected
    delay(500);
  }
}