
#define LDR_PIN 34
#define LED_PIN 18

// Hysteresis thresholds
#define DARK_THRESHOLD 2600
#define BRIGHT_THRESHOLD 2300

// Task intervals
const unsigned long SENSOR_INTERVAL = 250;
const unsigned long SERIAL_INTERVAL = 1000;

// Previous execution times
unsigned long previousSensorMillis = 0;
unsigned long previousSerialMillis = 0;

// Sensor and LED states
int lightValue = 0;
bool ledState = false;

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);

  digitalWrite(LED_PIN, LOW);

  Serial.println("================================");
  Serial.println(" NON-BLOCKING AUTOMATIC NIGHT LIGHT");
  Serial.println(" ESP32 + LDR SENSOR");
  Serial.println("================================");
}

void loop() {

  // Get current elapsed time
  unsigned long currentMillis = millis();

  // TASK 1: Read LDR every 250 milliseconds
  if (currentMillis - previousSensorMillis >= SENSOR_INTERVAL) {

    previousSensorMillis = currentMillis;

    // Read sensor
    lightValue = analogRead(LDR_PIN);

    // Hysteresis-based LED control
    if (lightValue > DARK_THRESHOLD) {
      ledState = true;
    }
    else if (lightValue < BRIGHT_THRESHOLD) {
      ledState = false;
    }

    // Update LED
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }

  // TASK 2: Print status every 1000 milliseconds
  if (currentMillis - previousSerialMillis >= SERIAL_INTERVAL) {

    previousSerialMillis = currentMillis;

    Serial.print("LDR Value: ");
    Serial.print(lightValue);

    Serial.print(" | LED Status: ");

    if (ledState) {
      Serial.println("ON - DARK ENVIRONMENT");
    }
    else {
      Serial.println("OFF - BRIGHT ENVIRONMENT");
    }

  }

  // No delay() here!
}
