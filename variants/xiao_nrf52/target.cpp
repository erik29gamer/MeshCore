#include <Arduino.h>
#include "target.h"
#include <helpers/ArduinoHelpers.h>

#ifdef DISPLAY_CLASS
  DISPLAY_CLASS display;
  MomentaryButton user_btn(PIN_USER_BTN, 1000, true, true);
#endif

XiaoNrf52Board board;

RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, SPI);

WRAPPER_CLASS radio_driver(radio, board);

VolatileRTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);

EnvironmentSensorManager sensors;

bool radio_init() {
    Serial.println("DIAG 3: entering radio_init");
    Serial.flush();

    Serial.println("DIAG 4: starting RTC / Wire");
    Serial.flush();

    rtc_clock.begin(Wire);

    Serial.println("DIAG 5: RTC / Wire complete");
    Serial.flush();

    Serial.println("DIAG 6: starting SX1262");
    Serial.flush();

    bool result = radio.std_init(&SPI);

    Serial.print("DIAG 7: radio init result = ");
    Serial.println(result ? "SUCCESS" : "FAILED");
    Serial.flush();

    return result;
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng); // create new random identity
}
