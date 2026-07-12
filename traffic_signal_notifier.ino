// projectdemo42@gmail.com

#define BLYNK_TEMPLATE_ID "TMPL3LGx6Vf8O"
#define BLYNK_DEVICE_NAME "traffic"
#define BLYNK_FIRMWARE_VERSION "0.1.0"

#define BLYNK_PRINT Serial
#define APP_DEBUG

// Uncomment your board, or configure a custom board in Settings.h
//#define USE_SPARKFUN_BLYNK_BOARD
#define USE_NODE_MCU_BOARD
//#define USE_WITTY_CLOUD_BOARD
//#define USE_WEMOS_D1_MINI

#include "BlynkEdgent.h"
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SS_PIN D4
#define RST_PIN D0

int red = D8;
int green = 3;

int rcount, gcount;
int rcounts, gcounts;

MFRC522 mfrc522(SS_PIN, RST_PIN); // Create MFRC522 instance.

WidgetLED greens(V0);
WidgetLED reds(V1);

void setup()
{
  Serial.begin(115200);

  pinMode(green, OUTPUT);
  pinMode(red, OUTPUT);

  lcd.begin();
  lcd.setCursor(1, 0);
  lcd.print("Smart Traffic");
  lcd.setCursor(1, 1);
  lcd.print("Alert System");

  SPI.begin();          // Initiate SPI bus
  mfrc522.PCD_Init();   // Initiate MFRC522

  BlynkEdgent.begin();

  delay(1000);
}

void loop() {
  // BlynkEdgent.run();

  if (!mfrc522.PICC_IsNewCardPresent())
  {
    rcount = rcount + 1;
    rcounts = rcount * 0.02;
    gcounts = gcount * 0.02;

    Serial.print("rcount=");
    Serial.println(rcounts);
    Serial.print("gcount=");
    Serial.println(gcounts);

    if (rcounts > 30)
    {
      // reds.off();
      // greens.on();
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print("Green :");
      lcd.setCursor(10, 0);
      lcd.print(gcounts);
      lcd.setCursor(2, 1);
      lcd.print("Red :");
      lcd.setCursor(10, 1);
      lcd.print("0");
      delay(20);

      digitalWrite(red, 0);
      digitalWrite(green, 1);
      Serial.print("green led starting");
      gcount = gcount + 3;
    }

    if (gcounts > 60)
    {
      // reds.on();
      // greens.off();
      Serial.print("green led ending");
      Serial.println("red led starting");
      digitalWrite(red, 1);
      digitalWrite(green, 0);
      rcount = 0;
    }

    if (rcounts < 30)
    {
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print("Green :");
      lcd.setCursor(10, 0);
      lcd.print(gcounts);
      lcd.setCursor(2, 1);
      lcd.print("Red :");
      lcd.setCursor(10, 1);
      lcd.print(rcounts);
      delay(20);

      Serial.print("red led starting");
      digitalWrite(red, 1);
      digitalWrite(green, 0);
      // reds.on();
      gcount = 0;
    }

    // lcd.clear();
    // lcd.setCursor(2,0);
    // lcd.print("Green :");
    // lcd.setCursor(10,0);
    // lcd.print(gcounts);
    // lcd.setCursor(2,1);
    // lcd.print("Red :");
    // lcd.setCursor(10,1);
    // lcd.print(rcounts);
    // delay(20);

    return;
  }

  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial())
  {
    return;
  }

  // Show UID on serial monitor
  Serial.println();
  Serial.print(" UID tag :");
  String content = "";
  byte letter;
  for (byte i = 0; i < mfrc522.uid.size; i++)
  {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  content.toUpperCase();
  Serial.println();

  if ((content.substring(1) == "23 2B 47 1C") ||
      (content.substring(1) == "93 04 3D 1C") ||
      (content.substring(1) == "93 99 97 AA")) // change UID of the card that you want to give access
  {
    BlynkEdgent.run();

    if (rcounts < 30)
    {
      Blynk.logEvent("alert");
      Serial.print("Alert send : ");
      Serial.println(rcounts);
      digitalWrite(red, 1);
      digitalWrite(green, 0);
      Blynk.virtualWrite(V2, rcounts);
    }
    else
    {
      Serial.print("Green Alert send : ");
      digitalWrite(red, 0);
      digitalWrite(green, 1);
      Blynk.logEvent("alerts");
    }
    delay(500);
  }
  else
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    Serial.println(" Access Denied ");
    delay(2000);
    lcd.clear();
    lcd.setCursor(3, 0);
    lcd.print("Please Enter");
    lcd.setCursor(4, 1);
    lcd.print("Correct Card");
    delay(200);
  }

  // Blynk.virtualWrite(V2, rcounts);
  // Blynk.virtualWrite(V3, gcounts);
  delay(200);
}
