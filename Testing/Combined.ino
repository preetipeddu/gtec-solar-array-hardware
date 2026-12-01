// Libraries for ambient temperature sensor (BME280)
#include <Adafruit_BME280.h>

// Libraries for panel temperature sensor (DS18B20)
#include <OneWire.h>
#include <DallasTemperature.h>

// Libraries for tilt sensor (MPU6050)
#include <Adafruit_MPU6050.h>

// Libraries for both the BME280 and MPU6050
#include <Adafruit_Sensor.h>
#include <Wire.h>


// Creating instances and variables
#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME280 bme; // I2C

const int oneWireBus = 4; // GPIO where the DS18B20 is connected to
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

Adafruit_MPU6050 mpu;


void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);
  while (!Serial)
    delay(10);

  // BME280 setup
  bme.begin(0x76);
  // DS18B20 setup
  sensors.begin();
  // MPU6050 setup
  mpu.begin();
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);

  delay(100);
}

void loop() {
  // put your main code here, to run repeatedly:

  // BME280
  float ambientTemp = bme.readTemperature();

  // DS18B20
  sensors.requestTemperatures();
  float panelTemp = sensors.getTempCByIndex(0);

  // MPU6050
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float tiltAngle = atan2(a.acceleration.x, a.acceleration.z); // the first parameter can change depending on which axis arrow on the sensor points up the slope of the panel
  tiltAngle = tiltAngle * (180.0 / PI);

  // Printing the obtained data on one line
  Serial.println(String(ambientTemp, 3) + "," + String(panelTemp, 3) + "," + String(tiltAngle, 3));

  delay(5000);
}