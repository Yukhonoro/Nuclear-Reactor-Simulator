#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define DHTPIN 13        
#define DHTTYPE DHT11  

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHTPIN, DHTTYPE);

int ledRed     = 23;
int ledYellow  = 19;
int ledGreen   = 18;
int speakerPin = 25;


void showCentered(const String &text, int size) {

  display.clearDisplay();
  display.setTextSize(size);
  display.setTextColor(SSD1306_WHITE);

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (SCREEN_WIDTH - w) / 2 - x1;
  int y = (SCREEN_HEIGHT - h) / 2 - y1;

  display.setCursor(x, y);
  display.println(text);

  display.display();
}


void readAndShowClimate() {

  float temp = dht.readTemperature();
  float hum  = dht.readHumidity(); 

  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT11 Fehler: Keine Messwerte");
    showCentered("DHT Error", 2);
  } else {
    Serial.print("Temperatur: ");
    Serial.print(temp);
    Serial.println(" °C");
    Serial.print("Luftfeuchtigkeit: ");
    Serial.print(hum);
    Serial.println(" %");

    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 8);
    display.print(temp, 1);
    display.println(" C");
    display.setCursor(0, 36);
    display.print(hum, 0);
    display.println(" %");
    display.display();
  }

  delay(2000);
}


void setup() {

  Serial.begin(115200);
  Serial.println("System bereit!");

  pinMode(ledRed, OUTPUT);
  pinMode(ledYellow, OUTPUT);
  pinMode(ledGreen, OUTPUT);
  pinMode(speakerPin, OUTPUT);

  dht.begin();  // Sensor

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED fehlgeschlagen");
    while (true);
  }

  showCentered("Ready", 2);
}


void loop() {

  Serial.println("3");
  digitalWrite(ledRed, HIGH);
  delay(1000);
  digitalWrite(ledRed, LOW);

  Serial.println("2");
  digitalWrite(ledYellow, HIGH);
  delay(1000);
  digitalWrite(ledYellow, LOW);

  Serial.println("1");
  digitalWrite(ledGreen, HIGH);
  delay(1000);
  digitalWrite(ledGreen, LOW);

  Serial.println("WOOOSH");

  for (int i = 0; i < 5; i++) {

    delay(100);

    digitalWrite(ledRed, HIGH);
    digitalWrite(ledYellow, HIGH);
    digitalWrite(ledGreen, HIGH);

    delay(100);

    digitalWrite(ledRed, LOW);
    digitalWrite(ledYellow, LOW);
    digitalWrite(ledGreen, LOW);
  }

  readAndShowClimate();

  Serial.println("--- Neuer Durchlauf ---");
}