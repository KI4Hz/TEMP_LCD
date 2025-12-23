
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>


// ===== DHT11 =====
DHT dht(D4, DHT11);

// ===== LCD I2C =====
LiquidCrystal_I2C lcd(0x3F, 16, 2); 
// ถ้าไม่ขึ้น ลองเปลี่ยน 0x27 เป็น 0x3F

float temperature;
float humidity;

// ตัวอักษรสัญลักษณ์องศา (°)
byte degreeSymbol[8] = {
  0b00110,
  0b01001,
  0b01001,
  0b00110,
  0b00000,
  0b00000,
  0b00000,
  0b00000
};

void setup() {
  Serial.begin(115200);
  dht.begin();

  // เริ่มต้น I2C
  Wire.begin(D2, D1);

  // เริ่ม LCD
  lcd.init();
  lcd.backlight();

  // สร้างตัวอักษรองศา
  lcd.createChar(0, degreeSymbol);

  lcd.setCursor(0, 0);
  lcd.print("DHT11 Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {
  temperature = dht.readTemperature(); // Celsius
  humidity    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    delay(2000);
    return;
  }

  // ===== Line 1 =====
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.write(byte(0));   // แสดงสัญลักษณ์ °
  lcd.print("C");

  // ===== Line 2 =====
  lcd.setCursor(0, 1);
  lcd.print("Humi: ");
  lcd.print(humidity, 1);
  lcd.print(" %");

  delay(2000);
}