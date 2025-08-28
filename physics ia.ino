// Pin configuration for HC-SR04
const int trigPin = 7;
const int echoPin = 8;

// Number of readings to average
const int numReadings = 10;

// Calibration factor for general distances
const float calibrationFactor = 1.07;

// Adjustment factors for different distance ranges
const float closeRangeAdjustmentFactor = 1.10;  // Factor to correct underestimation at close range
const float farRangeAdjustmentFactor = 0.98;    // Factor to correct overestimation at far range

// Distance thresholds for switching calibration (in cm)
const float closeRangeThreshold = 6.0;   // Below this distance, apply close range correction
const float farRangeThreshold = 15.0;    // Beyond this distance, apply far range correction

void setup() {
  // Initialize serial communication at 9600 baud
  Serial.begin(9600);

  // Set the trigPin as OUTPUT and the echoPin as INPUT
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

float getAverageDepth() {
  float totalDepth = 0;
  
  for (int i = 0; i < numReadings; i++) {
    // Trigger the ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Read the echo time in microseconds
    long duration = pulseIn(echoPin, HIGH);

    // Calculate distance in centimeters
    float depth = duration * 0.0343 / 2;
    
    // Accumulate depth readings
    totalDepth += depth;

    // Small delay between readings
    delay(50);
  }

  // Return the average of the readings
  return totalDepth / numReadings;
}

void loop() {
  // Get the average depth reading
  float averageDepth = getAverageDepth();

  // Apply the general calibration factor
  averageDepth *= calibrationFactor;

  // Apply range-specific adjustments
  if (averageDepth < closeRangeThreshold) {
    // Apply close range adjustment
    averageDepth *= closeRangeAdjustmentFactor;
  } else if (averageDepth > farRangeThreshold) {
    // Apply far range adjustment
    averageDepth *= farRangeAdjustmentFactor;
  }

  // Print the corrected water depth (distance to water surface) to the serial monitor
  Serial.print("Water Depth: ");
  Serial.print(averageDepth);
  Serial.println(" cm");

  // Delay before the next reading
  delay(1000);  // Take readings every second
}

