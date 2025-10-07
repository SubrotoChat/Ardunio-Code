// Define the pins we will use
const int sensorPin = A0;      // The analog pin connected to the sensor's A0 pin
const int warningPin = 13;     // The digital pin connected to the LED/buzzer

// Define the threshold value. You can change this later!
// This is the point where we decide the gas level is too high.
const int gasThreshold = 400;

void setup() {
  // Set the warning pin as an output
  pinMode(warningPin, OUTPUT);
  
  // Start the serial communication so we can see the sensor values
  // 9600 is the communication speed (baud rate)
  Serial.begin(9600);
} 

void loop() {
  // Read the analog value from the sensor
  // The value will be between 0 and 1023
  int sensorValue = analogRead(sensorPin);

  // Print the value to the Serial Monitor so we can see it
  Serial.print("Sensor Value: ");
  Serial.println(sensorValue);

  // Check if the sensor value is above our threshold
  if (sensorValue > gasThreshold) {
    // If it is, turn on the warning LED/buzzer
    digitalWrite(warningPin, HIGH);
    Serial.println("GAS DETECTED! WARNING!");
  } else {
    // If it's not, keep the warning LED/buzzer off
    digitalWrite(warningPin, LOW);
  }

  // Wait a little bit before checking again
  delay(100);
}
      