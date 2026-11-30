#include <Wire.h>
#include <Adafruit_VL53L0X.h>
#include <LiquidCrystal_I2C.h>

Adafruit_VL53L0X sensor;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  if (!sensor.begin()) {
    Serial.println("Sensor not found");
    lcd.print("Sensor not found");
    while (true);
  }

  lcd.setCursor(0, 0);
  lcd.print("Distance:");
}

void loop() {
  VL53L0X_RangingMeasurementData_t result;
  sensor.rangingTest(&result);

  lcd.setCursor(0, 1);

  if (result.RangeStatus == 4) {
    Serial.println("Out of range");
    lcd.print("Out of range    ");
  } else {
   float distance = result.RangeMilliMeter / 1000.0;

    Serial.print(distance, 2);
    Serial.println(" m");
  
    lcd.setCursor(0, 1);
    lcd.print(distance, 2);
    lcd.print(" m          ");
    lcd.print(" mm            ");
  }

  delay(500);
}
