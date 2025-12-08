#include <GyverBME280.h>
#include <LiquidCrystal_I2C.h>
#include <FastLED.h>

#define LED_PIN 12     // пин
#define LED_NUM 1    // количество светодиодов

#define MODE_CHANGE_TIMEOUT 5000

// цифры
uint8_t LT[8] = {0b00111,  0b01111,  0b11111,  0b11111,  0b11111,  0b11111,  0b11111,  0b11111};
uint8_t UB[8] = {0b11111,  0b11111,  0b11111,  0b00000,  0b00000,  0b00000,  0b00000,  0b00000};
uint8_t RT[8] = {0b11100,  0b11110,  0b11111,  0b11111,  0b11111,  0b11111,  0b11111,  0b11111};
uint8_t LL[8] = {0b11111,  0b11111,  0b11111,  0b11111,  0b11111,  0b11111,  0b01111,  0b00111};
uint8_t LB[8] = {0b00000,  0b00000,  0b00000,  0b00000,  0b00000,  0b11111,  0b11111,  0b11111};
uint8_t LR[8] = {0b11111,  0b11111,  0b11111,  0b11111,  0b11111,  0b11111,  0b11110,  0b11100};
uint8_t UMB[8] = {0b11111,  0b11111,  0b11111,  0b00000,  0b00000,  0b00000,  0b11111,  0b11111};
uint8_t LMB[8] = {0b11111,  0b00000,  0b00000,  0b00000,  0b00000,  0b11111,  0b11111,  0b11111};

CRGB leds[LED_NUM];

GyverBME280 bme;
LiquidCrystal_I2C lcd(0x27, 20, 4);

byte mode = 0;
unsigned long lastModeChange = millis();

float temp = 0;
float pressure = 0;
float humidity = 0;


void loadClockNumbers() {
    lcd.createChar(0, LT);
    lcd.createChar(1, UB);
    lcd.createChar(2, RT);
    lcd.createChar(3, LL);
    lcd.createChar(4, LB);
    lcd.createChar(5, LR);
    lcd.createChar(6, UMB);
    lcd.createChar(7, LMB);
}


void nextModeIfTime()
{
    if (lastModeChange < (millis() - MODE_CHANGE_TIMEOUT))
    {
        mode = (mode + 1) % 4;
        lastModeChange = millis();
    }
}

void drawMode()
{
    switch (mode)
    {
    case 0:
        lcd.print("HUMANITY ");
        lcd.print(humidity);
        lcd.print("%");
        break;
    case 1:
        lcd.print("Pressure ");
        lcd.print((int)pressure);
        lcd.print("mm");
        break;
    case 2:
        lcd.print("TEMPRATURE ");
        lcd.print(temp);
        lcd.print("\1C");
        break;
    case 3:
        lcd.print("CO2 ");
        break;
    default:
        lcd.print(mode);
        lcd.print("Error");
    };



}

void drawDig(byte dig, byte x, byte y) {
  switch (dig) {
    case 0:
      lcd.setCursor(x, y); // set cursor to column 0, line 0 (first row)
      lcd.write(0);  // call each segment to create
      lcd.write(1);  // top half of the number
      lcd.write(2);
      lcd.setCursor(x, y + 1); // set cursor to colum 0, line 1 (second row)
      lcd.write(3);  // call each segment to create
      lcd.write(4);  // bottom half of the number
      lcd.write(5);
      break;
    case 1:
      lcd.setCursor(x + 1, y);
      lcd.write(1);
      lcd.write(2);
      lcd.setCursor(x + 2, y + 1);
      lcd.write(5);
      break;
    case 2:
      lcd.setCursor(x, y);
      lcd.write(6);
      lcd.write(6);
      lcd.write(2);
      lcd.setCursor(x, y + 1);
      lcd.write(3);
      lcd.write(7);
      lcd.write(7);
      break;
    case 3:
      lcd.setCursor(x, y);
      lcd.write(6);
      lcd.write(6);
      lcd.write(2);
      lcd.setCursor(x, y + 1);
      lcd.write(7);
      lcd.write(7);
      lcd.write(5);
      break;
    case 4:
      lcd.setCursor(x, y);
      lcd.write(3);
      lcd.write(4);
      lcd.write(2);
      lcd.setCursor(x + 2, y + 1);
      lcd.write(5);
      break;
    case 5:
      lcd.setCursor(x, y);
      lcd.write(0);
      lcd.write(6);
      lcd.write(6);
      lcd.setCursor(x, y + 1);
      lcd.write(7);
      lcd.write(7);
      lcd.write(5);
      break;
    case 6:
      lcd.setCursor(x, y);
      lcd.write(0);
      lcd.write(6);
      lcd.write(6);
      lcd.setCursor(x, y + 1);
      lcd.write(3);
      lcd.write(7);
      lcd.write(5);
      break;
    case 7:
      lcd.setCursor(x, y);
      lcd.write(1);
      lcd.write(1);
      lcd.write(2);
      lcd.setCursor(x + 1, y + 1);
      lcd.write(0);
      break;
    case 8:
      lcd.setCursor(x, y);
      lcd.write(0);
      lcd.write(6);
      lcd.write(2);
      lcd.setCursor(x, y + 1);
      lcd.write(3);
      lcd.write(7);
      lcd.write(5);
      break;
    case 9:
      lcd.setCursor(x, y);
      lcd.write(0);
      lcd.write(6);
      lcd.write(2);
      lcd.setCursor(x + 1, y + 1);
      lcd.write(4);
      lcd.write(5);
      break;
    case 10:
      lcd.setCursor(x, y);
      lcd.write(32);
      lcd.write(32);
      lcd.write(32);
      lcd.setCursor(x, y + 1);
      lcd.write(32);
      lcd.write(32);
      lcd.write(32);
      break;
  }
}


void setup()
{
    lcd.init();
    lcd.noBacklight();

    FastLED.addLeds<WS2812B, LED_PIN>(leds, LED_PIN);

    Serial.begin(9600);

    bme.setMode(NORMAL_MODE);
    bme.setStandbyTime(STANDBY_125MS);
    bme.begin();

    loadClockNumbers();
}


void loop()
{
    leds[0] = CRGB::Red;

    const int light = analogRead(14);
    const int lightPercent = (int)((4096.0 - light) / 4096.0 * 100.0);

    FastLED.setBrightness(max(lightPercent * 2.5, 1.0));
    FastLED.show();

    if (!bme.isMeasuring())
    {
        temp = bme.readTemperature();
        pressure = pressureToMmHg(bme.readPressure());
        humidity = bme.readHumidity();
    }

    nextModeIfTime();

    lcd.clear();

    drawDig(1, 4, 0);

    lcd.setCursor(0, 3);

    drawMode();

    delay(500);
}
