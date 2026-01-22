/**
* @file Blind_Assist_Prototype.ino
* @author Project Team (Mridul Joshi, Arshdeep Kaur, Richa Roy, Sourav)
* @brief Firmware for a prototype of the Blind Assist specs.
* @version 1.0
* @details This code runs on a standard Arduino-compatible board. It uses an
* HC-SR04 ultrasonic sensor to detect obstacles within a short range (40 cm)
* and activates a buzzer to provide an auditory alert. This serves as the
* proof-of-concept before implementing the vibration motor and power-saving modes.
*/
// Section 1: Pin Definitions
#define TRIG_PIN 8 // The pin that sends the ultrasonic pulse
#define ECHO_PIN 9 // The pin that receives the echo
#define FEEDBACK_PIN 2 // The pin connected to the buzzer/vibration motor
// Section 2: Global Variables
long duration; // Variable to store the echo pulse duration in microseconds
int distance; // Variable to store the calculated distance in centimeters
// Section 3: Setup Function
// This function runs only once when the board is powered on or reset.
void setup() {
// Configure the pin modes for the sensor and feedback device.
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);
pinMode(FEEDBACK_PIN, OUTPUT);
// Initialize Serial Monitor for debugging purposes at a baud rate of 9600.
Serial.begin(9600);
}
// Section 4: Main Loop
// This function runs continuously.
void loop() {
// --- Step 1: Trigger the Sensor to Send a Pulse ---
// To ensure a clean pulse, first set the TRIG_PIN to LOW.

digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(2);
// Send a 10-microsecond HIGH pulse to the TRIG_PIN to start the measurement.
digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);
// --- Step 2: Read the Echo and Calculate the Distance ---
// The pulseIn() function reads the time (in microseconds) that the ECHO_PIN
// stays HIGH. This is the round-trip time for the sound wave.
duration = pulseIn(ECHO_PIN, HIGH);
// Convert the time duration into distance in centimeters.
// Speed of sound is approx. 343 m/s, which is 0.034 cm/μs.
// The duration is for the round trip, so we divide the result by 2.
distance = duration * 0.034 / 2;
// Print the calculated distance to the Serial Monitor for debugging.
Serial.print("Distance: ");
Serial.print(distance);
Serial.println(" cm");
// --- Step 3: Decision Logic and Feedback ---
// Check if the distance is within the short-range threshold (less than 40 cm).
// Also check if distance is greater than 0 to filter out invalid readings.
if (distance > 0 && distance < 40) {
digitalWrite(FEEDBACK_PIN, HIGH); // Turn the feedback device ON
} else {
digitalWrite(FEEDBACK_PIN, LOW); // Turn the feedback device OFF
}
// --- Step 4: Delay for Stability ---
// Wait for 200 milliseconds before starting the next loop iteration.
delay(200);
}
