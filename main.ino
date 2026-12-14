#include <Wire.h>
#include <Adafruit_PN532.h>

#define PN532_IRQ 4
#define PN532_RESET 5
#define LED_OK 12
#define LED_ERR 13

Adafruit_PN532 nfc(PN532_IRQ, PN532_RESET);

void setup() {
  Serial.begin(115200);
  pinMode(LED_OK, OUTPUT);
  pinMode(LED_ERR, OUTPUT);
  nfc.begin();
  if (!nfc.getFirmwareVersion()) {
    Serial.println("PN532 not found");
    while (1);
  }
  nfc.SAMConfig();
  Serial.println("NFC Authenticator Ready");
}

void loop() {
  uint8_t uid[7];
  uint8_t uidLength;
  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 500)) {
    Serial.print("Token UID: ");
    for (uint8_t i = 0; i < uidLength; i++) Serial.print(uid[i], HEX);
    Serial.println();
    digitalWrite(LED_OK, HIGH);
    delay(1000);
    digitalWrite(LED_OK, LOW);
  }
}
