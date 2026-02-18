#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define LORA_SS 10
#define LORA_RST 9
#define LORA_DIO0 2
#define BUZZER 3
#define LED 4
#define LORA_FREQ 433E6

String topic = "", payload = "";
String CORRECT_PIN = "1234";
bool unlocked = false;

void parseFrame(String frame) {
  int i = frame.indexOf('|');
  if (i == -1) {
    topic = "unknown";
    payload = frame;
  } else {
    topic = frame.substring(0, i);
    payload = frame.substring(i + 1);
  }
}

void showPINScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ENTER PIN:");
  Serial.println("ENTER PIN:");
}

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("RX Starting...");
  delay(1000);
  lcd.clear();

  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_FREQ)) {
    lcd.print("LoRa FAILED!");
    while (1);
  }

  Serial.println("RX Ready, waiting for PIN...");
  showPINScreen();
}

void loop() {

  if (!unlocked) {
    if (Serial.available()) {
      String pin = Serial.readStringUntil('\n');
      pin.trim();

      // Correct PIN
      if (pin == CORRECT_PIN) {
        unlocked = true;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("PIN CORRECT");
        lcd.setCursor(0, 1);
        lcd.print("UNLOCKED!");
        digitalWrite(LED, HIGH);
        tone(BUZZER, 800, 200);
        delay(250);
        digitalWrite(LED, LOW);
        Serial.println("Unlocked!");
        delay(1500);
        lcd.clear();
      } 
      else {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("WRONG PIN!");
        lcd.setCursor(0, 1);
        lcd.print("TRY AGAIN");
        tone(BUZZER, 1500, 500);
        delay(600);
        Serial.println("Wrong PIN entered!");
        delay(1200);
        showPINScreen();
      }
    }
    return;
  }

  int packetSize = LoRa.parsePacket();
  if (!packetSize) return;

  String frame = "";
  while (LoRa.available())
    frame += (char)LoRa.read();

  Serial.print("Received: ");
  Serial.println(frame);

  parseFrame(frame);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Topic: ");
  lcd.print(topic.substring(0, 16));

  lcd.setCursor(0, 1);
  lcd.print("Msg: ");
  lcd.print(payload.substring(0, 16));

  digitalWrite(LED, HIGH);
  tone(BUZZER, 1000, 200);
  delay(250);
  digitalWrite(LED, LOW);

  Serial.println("Topic: " + topic);
  Serial.println("Payload: " + payload);
}
