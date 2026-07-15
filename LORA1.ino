#include <SPI.h>
#include <RadioLib.h>

#define LORA_SCK   12
#define LORA_MISO  13
#define LORA_MOSI  11
#define LORA_NSS   10
#define LORA_RST   8
#define LORA_DIO0  9
SX1278 radio = new Module(LORA_NSS, LORA_DIO0, LORA_RST, -1, SPI);

#define NUT_1 16
#define NUT_2 17
#define NUT_3 1

bool denKhachQuatBat = false, denBepNguBat = false, motorBat = false;
unsigned long lanNhanCuoi1 = 0, lanNhanCuoi2 = 0, lanNhanCuoi3 = 0;
const unsigned long debounceTime = 200;

void guiLenh(String lenh) {
  Serial.print("[Gui] " + lenh);
  // Gửi tối đa 3 lần
  for (int i = 0; i < 3; i++) {
    int err = radio.transmit(lenh);
    if (err == RADIOLIB_ERR_NONE) {
      Serial.println(" -> OK");
      return;
    }
    delay(50);
  }
  Serial.println(" -> Loi");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Remote SF10");

  pinMode(NUT_1, INPUT_PULLUP);
  pinMode(NUT_2, INPUT_PULLUP);
  pinMode(NUT_3, INPUT_PULLUP);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI);
  SPI.setFrequency(100000);
  pinMode(LORA_NSS, OUTPUT); digitalWrite(LORA_NSS, HIGH);
  pinMode(LORA_RST, OUTPUT);
  digitalWrite(LORA_RST, LOW); delay(10);
  digitalWrite(LORA_RST, HIGH); delay(10);

  int state = radio.begin(433.0, 125.0, 10, 5, 0x12, 10, 8);
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("LoRa OK");
  } else {
    Serial.print("Loi: "); Serial.println(state);
    while (1) delay(1000);
  }
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(NUT_1) == LOW && now - lanNhanCuoi1 > debounceTime) {
    lanNhanCuoi1 = now;
    denKhachQuatBat = !denKhachQuatBat;
    guiLenh(denKhachQuatBat ? "NUT1:ON" : "NUT1:OFF");
  }

  if (digitalRead(NUT_2) == LOW && now - lanNhanCuoi2 > debounceTime) {
    lanNhanCuoi2 = now;
    denBepNguBat = !denBepNguBat;
    guiLenh(denBepNguBat ? "NUT2:ON" : "NUT2:OFF");
  }

  if (digitalRead(NUT_3) == LOW && now - lanNhanCuoi3 > debounceTime) {
    lanNhanCuoi3 = now;
    motorBat = !motorBat;
    guiLenh(motorBat ? "NUT3:ON" : "NUT3:OFF");
  }
}