// Bring-up test for XiaoGator: no MeshCore code, just USB serial + LED + pins.
// Place at: MeshCore/test_alive/main.cpp
#include <Arduino.h>
#include <Wire.h>

static int stage = 0;
static int ticks = 0;

void setup() {
  Serial.begin(115200);
  // Xiao module LEDs are active-low; 11=red, 12=blue, 13=green
  pinMode(11, OUTPUT); pinMode(12, OUTPUT); pinMode(13, OUTPUT);
  digitalWrite(11, HIGH); digitalWrite(12, HIGH); digitalWrite(13, HIGH);
  pinMode(P_LORA_BUSY, INPUT);
  pinMode(P_LORA_RESET, OUTPUT);
  digitalWrite(P_LORA_RESET, HIGH);
}

void loop() {
  digitalWrite(13, LOW); delay(150); digitalWrite(13, HIGH);   // green blink = loop running
  delay(850);
  ticks++;

  if (stage == 0 && ticks == 5) {          // stage 1: bring up I2C like MeshCore does
    Serial.println("-- starting Wire on D7/D6");
    Wire.setPins(PIN_WIRE_SDA, PIN_WIRE_SCL);
    Wire.begin();
    stage = 1;
  } else if (stage == 1 && ticks == 10) {  // stage 2: pulse radio reset
    Serial.println("-- pulsing radio RESET (D3)");
    digitalWrite(P_LORA_RESET, LOW); delay(10);
    digitalWrite(P_LORA_RESET, HIGH); delay(50);
    stage = 2;
  }

  Serial.print("alive stage="); Serial.print(stage);
  Serial.print(" tick="); Serial.print(ticks);
  Serial.print(" BUSY="); Serial.println(digitalRead(P_LORA_BUSY));
}
