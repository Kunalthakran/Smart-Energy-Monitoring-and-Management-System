#define BLYNK_TEMPLATE_ID "TMPL3zcbFU4Oj"
#define BLYNK_TEMPLATE_NAME "Smart Energy Monitoring System"
#define BLYNK_AUTH_TOKEN "YWGV-ziJ5b0UjoA6b3GjybNfx6ktst91"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

char ssid[] = "KRMU.";
char pass[] = "12345678k";

#define CURRENT_PIN 34
#define VOLTAGE_PIN 35
#define RELAY_PIN 5

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

float voltage;
float current;
float power;
float energy = 0;
float temperature;

BlynkTimer timer;

void readSensors()
{
  int vRaw = analogRead(VOLTAGE_PIN);
  voltage = (vRaw / 4095.0) * 250;

  int cRaw = analogRead(CURRENT_PIN);
  current = ((cRaw - 2048) * 5.0) / 4095.0;

  power = voltage * current;

  energy += power * (2.0 / 3600.0);

  temperature = dht.readTemperature();

  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V2, power);
  Blynk.virtualWrite(V3, energy);
  Blynk.virtualWrite(V4, temperature);

  display.clearDisplay();
  display.setCursor(0,0);

  display.print("V: "); display.println(voltage);
  display.print("I: "); display.println(current);
  display.print("P: "); display.println(power);
  display.print("E: "); display.println(energy);
  display.print("T: "); display.println(temperature);

  display.display();

  if(power > 500)
  {
    digitalWrite(RELAY_PIN, LOW);
  }
  else
  {
    digitalWrite(RELAY_PIN, HIGH);
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  dht.begin();

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, readSensors);
}

void loop()
{
  Blynk.run();
  timer.run();
}
