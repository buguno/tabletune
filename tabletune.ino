#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <SD.h>

Adafruit_MPU6050 mpu;
File dataFile;  // object responsible for writing/reading the SD card

const int chipSelect = D8; // changed to D8 (GPIO15) to avoid I2C conflict on D2/D1
const int BUFFER_SIZE = 10;

bool sdCardOk = true;
String dataBuffer = "";
int bufferCount = 0;

struct PitchRoll {
  float pitch;
  float roll;
};

PitchRoll calculatePitchAndRoll(float accel_x, float accel_y, float accel_z) {
  PitchRoll result;
  // Pitch: Rotation around the Y-axis
  result.pitch = atan2(-accel_x, sqrt(accel_y * accel_y + accel_z * accel_z)) * 180.0 / PI;

  // Roll: Rotation around the X-axis
  result.roll = atan2(accel_y, accel_z) * 180.0 / PI;

  return result;
}

void setup(void) {
  Serial.begin(115200);

  while (!Serial) {
    // will pause Zero, Leonardo, etc until serial console opens
    delay(10);
  }

  Wire.begin(D2, D1);

  // Try to initialize
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

  // We don't need gyroscope for this application, but we configure it for safety
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);

  // IMPORTANT: 44Hz Filter.
  // Low enough to remove electrical noise,
  // but high enough to capture the mechanical vibration of the table.
  mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

  Serial.println("");
  delay(100);

  // if the SD card is not found or not initialized, the code should not proceed
  if (!SD.begin(chipSelect)) {
    Serial.println("Error: SD card not found or not initialized");
    sdCardOk = false;
    return;
  }
  delay(3000);
}

void loop() {
  // Get new sensor events with the readings
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Print out the values
  Serial.print("AccelX:");
  Serial.print(a.acceleration.x);
  Serial.print(",");
  Serial.print("AccelY:");
  Serial.print(a.acceleration.y);
  Serial.print(",");
  Serial.print("AccelZ:");
  Serial.print(a.acceleration.z);
  Serial.println("");

  PitchRoll pr = calculatePitchAndRoll(a.acceleration.x, a.acceleration.y, a.acceleration.z);

  Serial.print("Pitch:");
  Serial.print(pr.pitch);
  Serial.print(",");
  Serial.print("Roll:");
  Serial.print(pr.roll);
  Serial.println("");

  // add the data to the buffer
  dataBuffer += String(a.acceleration.x) + ";" +
                String(a.acceleration.y) + ";" +
                String(a.acceleration.z) + ";" +
                String(pr.pitch) + ";" +
                String(pr.roll) + "\n";

  bufferCount++;

  // if bufferCount is greater than or equal to BUFFER_SIZE, save the buffer to the SD card
  if (bufferCount >= BUFFER_SIZE) {
    if (sdCardOk) {
      dataFile = SD.open("mpu6050.csv", FILE_WRITE);
      if (dataFile) {
        dataFile.print(dataBuffer);
        dataFile.close();
        Serial.println("Buffer saved to SD card.");
      } else {
        Serial.println("Error: Failed to open file for writing");
      }
    }
    // reset the buffer and the counter
    dataBuffer = "";
    bufferCount = 0;
  }

  delay(200);
}
