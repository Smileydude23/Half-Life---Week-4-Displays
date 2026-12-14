#include <Wire.h>
#include <DHT.h>
#include <RTClib.h>
#include <TM1637Display.h>
#include <Adafruit_NeoPixel.h>
#define PIN_DISP_CLK  1
#define PIN_DISP_DIO  2
#define PIN_DHTDATA   3
#define PIN_SDA       4
#define PIN_SCL       5
#define PIN_NEODATA   6
#define PIN_ENC_A     7
#define PIN_ENC_B     8
#define PIN_S1        9
#define PIN_LED_1     10
#define PIN_LED_2     11
#define DHTTYPE DHT11
#define NUM_PIXELS 20

DHT dht(PIN_DHTDATA, DHTTYPE);
RTC_DS3231 rtc;
TM1637Display display(PIN_DISP_CLK, PIN_DISP_DIO);
Adafruit_NeoPixel strip(NUM_PIXELS, PIN_NEODATA, NEO_GRB + NEO_KHZ800);
enum DisplayMode {
  TIME_MODE,
  TEMP_MODE,
  HUMID_MODE
};
DisplayMode currentMode = TIME_MODE;
const unsigned long RETURN_TO_TIME_TIMEOUT = 15000;
const unsigned long DHT_READ_INTERVAL = 2000;
const unsigned long DEBOUNCE_DELAY = 50;
unsigned long modeSwitchTime = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastRainbowUpdate = 0;
unsigned long lastDHTRead = 0;
int brightnessLevel = 4;
uint8_t lastEncoderState;
int encoderPosition = 0;
int lastButtonReading = HIGH;
int stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;
float temperatureC = 0.0f;
float humidityPercent = 0.0f;
bool dhtReadingValid = false;
uint16_t rainbowHue = 0;
bool colonBlink = false;
const int8_t encoderTable[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_S1, INPUT_PULLUP);

  pinMode(PIN_LED_1, OUTPUT);
  pinMode(PIN_LED_2, OUTPUT);

  Wire.begin(PIN_SDA, PIN_SCL);
  dht.begin();
  display.setBrightness(brightnessLevel);
  display.clear();
  strip.begin();
  strip.show();
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC module!");
  }
  if (rtc.lostPower()) {
    Serial.println("RTC lost power; setting time from compile time.");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  uint8_t a = digitalRead(PIN_ENC_A);
  uint8_t b = digitalRead(PIN_ENC_B);
  lastEncoderState = (a << 1) | b;
  lastDHTRead = millis() - DHT_READ_INTERVAL;
}

void loop() {
  handleEncoder();
  handleButton();
  updateDHT();
  updateDisplayAndLEDs();
  updateRainbowBorder();
}

void handleEncoder() {
  uint8_t a = digitalRead(PIN_ENC_A);
  uint8_t b = digitalRead(PIN_ENC_B);
  uint8_t currentState = (a << 1) | b;
  if (currentState != lastEncoderState) {
    uint8_t tableIndex = (lastEncoderState << 2) | currentState;
    encoderPosition += encoderTable[tableIndex];
    lastEncoderState = currentState;
    if (encoderPosition >= 4) {
      encoderPosition = 0;
      if (brightnessLevel < 7) {
        brightnessLevel++;
        display.setBrightness(brightnessLevel);
      }
      Serial.print("Brightness level: ");
      Serial.println(brightnessLevel);
    }
    else if (encoderPosition <= -4) {
      encoderPosition = 0;
      if (brightnessLevel > 1) {
        brightnessLevel--;
        display.setBrightness(brightnessLevel);
      }
      Serial.print("Brightness level: ");
      Serial.println(brightnessLevel);
    }
  }
}

void handleButton() {
  int reading = digitalRead(PIN_S1);
  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    if (reading != stableButtonState) {
      stableButtonState = reading;
      if (stableButtonState == LOW) {
        if (currentMode == TIME_MODE) {
          currentMode = TEMP_MODE;
        }
        else if (currentMode == TEMP_MODE) {
          currentMode = HUMID_MODE;
        }
        else {
          currentMode = TIME_MODE;
        }
        modeSwitchTime = millis();
      }
    }
  }
  lastButtonReading = reading;
  if (currentMode != TIME_MODE &&
      millis() - modeSwitchTime >= RETURN_TO_TIME_TIMEOUT) {
    currentMode = TIME_MODE;
  }
}

void updateDHT() {
  if (millis() - lastDHTRead < DHT_READ_INTERVAL) {
    return;
  }
  lastDHTRead = millis();
  float newTemperature = dht.readTemperature();
  float newHumidity = dht.readHumidity();
  if (isnan(newTemperature) || isnan(newHumidity)) {
    Serial.println("DHT11 read failed.");
    dhtReadingValid = false;
    return;
  }
  temperatureC = newTemperature;
  humidityPercent = newHumidity;
  dhtReadingValid = true;
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.print(" C, Humidity: ");
  Serial.print(humidityPercent);
  Serial.println(" %");
}

uint8_t encodeTwoDigitValue(int value) {
  value = constrain(value, 0, 99);
  int tens = value / 10;
  int ones = value % 10;
  return tens * 10 + ones;
}

void displayTwoDigitValue(int value, uint8_t finalCharacter) {
  value = constrain(value, 0, 99);
  int tens = value / 10;
  int ones = value % 10;
  uint8_t data[] = {
    display.encodeDigit(tens),
    display.encodeDigit(ones),
    0x00,
    finalCharacter
  };
  display.setSegments(data);
}

void updateDisplayAndLEDs() {
  if (millis() - lastDisplayUpdate < 250) {
    return;
  }
  lastDisplayUpdate = millis();
  DateTime now = rtc.now();
  int hour12 = now.hour();
  bool isPM = false;
  if (hour12 >= 12) {
    isPM = true;
    if (hour12 > 12) {
      hour12 -= 12;
    }
  }
  if (hour12 == 0) {
    hour12 = 12;
  }
  if (currentMode == TIME_MODE) {
    digitalWrite(PIN_LED_1, isPM ? LOW : HIGH);
    digitalWrite(PIN_LED_2, isPM ? HIGH : LOW);
    colonBlink = !colonBlink;
    int displayValue = hour12 * 100 + now.minute();
    display.showNumberDecEx(
      displayValue,
      colonBlink ? 0b01000000 : 0,
      true
    );
  }
  else if (currentMode == TEMP_MODE) {
    digitalWrite(PIN_LED_1, LOW);
    digitalWrite(PIN_LED_2, LOW);
    int temp = dhtReadingValid
                 ? constrain((int)temperatureC, 0, 99)
                 : 0;
    displayTwoDigitValue(temp, 0b00111001);
  }
  else if (currentMode == HUMID_MODE) {
    digitalWrite(PIN_LED_1, LOW);
    digitalWrite(PIN_LED_2, LOW);
    int hum = dhtReadingValid
                ? constrain((int)humidityPercent, 0, 99)
                : 0;
    displayTwoDigitValue(hum, 0b01110110);
  }
}

void updateRainbowBorder() {
  if (millis() - lastRainbowUpdate < 20) {
    return;
  }
  lastRainbowUpdate = millis();
  strip.setBrightness(brightnessLevel * 25);
  for (uint16_t i = 0; i < strip.numPixels(); i++) {
    uint16_t pixelHue =
      rainbowHue + (uint32_t)i * 65536UL / strip.numPixels();
    strip.setPixelColor(
      i,
      strip.gamma32(strip.ColorHSV(pixelHue))
    );
  }
  strip.show();
  rainbowHue += 256;
}