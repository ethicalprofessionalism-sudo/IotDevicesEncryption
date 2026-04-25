// THIS IS THE CODE THAT SHOULD BE WRITTEN IN THE ARDUINO IDE NOT VS CODE, AS IT IS FOR THE ENCRYPTION AND DATA COLLECION FROM THE SENSORS CONNECTED ON THE BREADBOARD

#include "DHT.h"
#include "mbedtls/aes.h"

#define DHTPIN 4
#define DHTTYPE DHT22

const int touchPin = 15;
const int soundPin = 21;

DHT dht(DHTPIN, DHTTYPE);

// AES Key
const unsigned char key[16] = {
  0x10,0x22,0x33,0x44,
  0x55,0x66,0x77,0x88,
  0x99,0xAA,0xBB,0xCC,
  0xDD,0xEE,0xFF,0x11
};

unsigned char iv[16] = {
  0x01,0x02,0x03,0x04,
  0x05,0x06,0x07,0x08,
  0x09,0x0A,0x0B,0x0C,
  0x0D,0x0E,0x0F,0x10
};

int addPadding(unsigned char *buf, int len) {
  int pad = 16 - (len % 16);
  for (int i = 0; i < pad; i++) buf[len + i] = pad;
  return len + pad;
}

void printHex(unsigned char *buf, int len) {
  for (int i = 0; i < len; i++) {
    if (buf[i] < 16) Serial.print("0");
    Serial.print(buf[i], HEX);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  pinMode(touchPin, INPUT);
  pinMode(soundPin, INPUT);
  randomSeed(millis());
  delay(2000);
}

void loop() {

  int touch = digitalRead(touchPin);
  int sound = digitalRead(soundPin);

  String touchText = (touch == HIGH) ? "DETECTED" : "NOT DETECTED";
  String soundText = (sound == HIGH) ? "LOUD" : "QUIET";

  float t=dht.readTemperature();

  String tempText = String(t,1);

  String msg =
    touchText + "," +
    soundText + "," +
    tempText;

  unsigned char plain[128];
  unsigned char cipher[128];
  unsigned char iv_copy[16];

  memset(plain, 0, sizeof(plain));
  memset(cipher, 0, sizeof(cipher));
  memcpy(iv_copy, iv, 16);

  int len = msg.length();
  memcpy(plain, msg.c_str(), len);

  len = addPadding(plain, len);

  mbedtls_aes_context aes;
  mbedtls_aes_init(&aes);
  mbedtls_aes_setkey_enc(&aes, key, 128);

  mbedtls_aes_crypt_cbc(
    &aes,
    MBEDTLS_AES_ENCRYPT,
    len,
    iv_copy,
    plain,
    cipher
  );

  mbedtls_aes_free(&aes);

  printHex(cipher, len);

  delay(2000);
}