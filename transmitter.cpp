// Text Transmission 
#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// LoRa Pins
#define LORA_SS   10
#define LORA_RST  9
#define LORA_DIO0 2

// Buzzer + LED fixed
#define BUZZER 3
#define LED    4

#define LORA_FREQ 433E6

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("TX Starting...");
  delay(1000);
  lcd.clear();

  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    lcd.print("LoRa FAIL!");
    while (1);
  }

  lcd.print("TX Ready");
  Serial.println("TX Ready!");
  delay(1000);
  lcd.clear();
}

void loop() {
  String topic   = "alert";
  String payload = "Hello LoRa!";

  String frame = topic + "|" + payload;

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Sending:");
  lcd.setCursor(0,1);
  lcd.print(payload);

  // Send beep + LED blink
  digitalWrite(LED, HIGH);
  tone(BUZZER, 1200, 200);
  delay(200);
  digitalWrite(LED, LOW);

  LoRa.beginPacket();
  LoRa.print(frame);
  LoRa.endPacket();

  Serial.println("Sent: " + frame);

  delay(2000);
}
