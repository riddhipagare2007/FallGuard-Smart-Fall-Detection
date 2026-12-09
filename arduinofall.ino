
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <SoftwareSerial.h>

Adafruit_MPU6050 mpu;

// SIM800L connections
// Arduino D10 receives from SIM800L TX
// Arduino D11 transmits to SIM800L RX
SoftwareSerial sim800l(10, 11);

// Hardware pins
const int BUZZER_PIN = 8;

// Detection thresholds
const float FREE_FALL_THRESHOLD = 4.0;
const float IMPACT_THRESHOLD = 22.0;

const unsigned long FALL_WINDOW = 1200;
const unsigned long BUZZER_DURATION = 3000;

// Replace with your emergency contact number
const char PHONE_NUMBER[] = "+91XXXXXXXXXX";

bool freeFallDetected = false;
bool buzzerActive = false;

unsigned long freeFallTime = 0;
unsigned long buzzerStartTime = 0;

void setup() {
  Serial.begin(9600);
  sim800l.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin();

  Serial.println("FallGuard Initializing...");

  if (!mpu.begin()) {
    Serial.println("MPU6050 not detected!");
    while (1) {
      delay(100);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("MPU6050 Connected!");
  Serial.println("Starting GSM Module...");

  delay(1000);
  sim800l.println("AT");

  Serial.println("FallGuard System Ready!");
}

void loop() {
  sensors_event_t acceleration;
  sensors_event_t gyro;
  sensors_event_t temperature;

  mpu.getEvent(&acceleration, &gyro, &temperature);

  float ax = acceleration.acceleration.x;
  float ay = acceleration.acceleration.y;
  float az = acceleration.acceleration.z;

  float totalAcceleration = sqrt(
    ax * ax + ay * ay + az * az
  );

  Serial.print("Acceleration: ");
  Serial.println(totalAcceleration);

  unsigned long currentTime = millis();

  // Detect free fall
  if (totalAcceleration < FREE_FALL_THRESHOLD &&
      !freeFallDetected) {

    freeFallDetected = true;
    freeFallTime = currentTime;

    Serial.println("Possible free fall detected!");
  }

  // Detect impact after free fall
  if (freeFallDetected) {

    if (currentTime - freeFallTime > FALL_WINDOW) {
      freeFallDetected = false;
    }

    else if (totalAcceleration > IMPACT_THRESHOLD) {

      Serial.println("FALL DETECTED!");

      activateBuzzer();
      sendSMS();

      freeFallDetected = false;
    }
  }

  // Turn off buzzer after 3 seconds
  if (buzzerActive &&
      currentTime - buzzerStartTime >= BUZZER_DURATION) {

    digitalWrite(BUZZER_PIN, LOW);
    buzzerActive = false;

    Serial.println("Buzzer OFF");
  }

  delay(10);
}

void activateBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);

  buzzerActive = true;
  buzzerStartTime = millis();

  Serial.println("Emergency buzzer activated!");
}

void sendSMS() {
  Serial.println("Sending emergency SMS...");

  sim800l.println("AT+CMGF=1");
  delay(500);

  sim800l.print("AT+CMGS=\"");
  sim800l.print(PHONE_NUMBER);
  sim800l.println("\"");

  delay(1000);

  sim800l.print(
    "ALERT! A possible fall has been detected. "
    "Please check immediately."
  );

  sim800l.write(26); // CTRL+Z to send SMS

  delay(5000);

  Serial.println("SMS command sent.");
}
