// Portfolio bench build: load commands are printed over serial.
// Physical load outputs remain inputs. Use an isolated low-voltage fixture.
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static void recordLoadCommand(uint8_t pin, uint8_t request) {
  static bool seen[64] = {};
  static uint8_t previous[64] = {};
  if (pin >= 64 || (seen[pin] && previous[pin] == request)) return;
  seen[pin] = true;
  previous[pin] = request;
  Serial.print("Load request on GPIO ");
  Serial.print(pin);
  Serial.print(": ");
  Serial.println(request);
}



#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 4

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

#define BUTTON_PIN 4
#define RELAY_PIN  5
#define I2C_SDA    21
#define I2C_SCL    22

float voltage = 12.0;
float current = 0.50;
float temperature = 31.8;

unsigned long lastUpdate = 0;
const unsigned long updateInterval = 800;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, INPUT);
  recordLoadCommand(RELAY_PIN, LOW); // Transistor off = Relay OFF

  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(4, 1);
  lcd.print("SMART EV");
  lcd.setCursor(4, 2);
  lcd.print("CHARGER");

  delay(3000);
  lcd.clear();
}

void loop() {
  bool isButtonOn = (digitalRead(BUTTON_PIN) == LOW);

  // Transistor ke sath: HIGH = Relay ON, LOW = Relay OFF
  if (isButtonOn) {
    recordLoadCommand(RELAY_PIN, HIGH);
  } else {
    recordLoadCommand(RELAY_PIN, LOW);
  }

  if (millis() - lastUpdate >= updateInterval) {
    lastUpdate = millis();

    float voltNoise = random(-8, 9) / 100.0;
    float currNoise = random(-4, 5) / 100.0;
    float tempStep  = random(-2, 3) / 10.0;

    voltage = 12.0 + voltNoise;
    current = isButtonOn ? (1.00 + currNoise) : (0.50 + currNoise);

    temperature += tempStep;
    if (temperature < 30.0) temperature = 30.2;
    if (temperature > 35.0) temperature = 34.8;

    lcd.setCursor(0, 0);
    lcd.print(isButtonOn ? "Status: CHARGING" : "Status: STANDBY ");

    lcd.setCursor(0, 1);
    lcd.print("Volt : ");
    lcd.print(voltage, 2);
    lcd.print(" V   ");

    lcd.setCursor(0, 2);
    lcd.print("Curr : ");
    lcd.print(current, 2);
    lcd.print(" A   ");

    lcd.setCursor(0, 3);
    lcd.print("Temp : ");
    lcd.print(temperature, 1);
    lcd.print((char)223);
    lcd.print("C   ");
  }
}