#include <Arduino.h>
#include "pinout.h"
#include "defines.h"

#include "Servo.h"
#include "LiquidCrystal_I2C.h"
#include "HX711.h"
#include "lcd.h"
#include "button.h"
#include "ui.h"
#include "my_eeprom.h"

#define TENZO_SCALE 0.378f

Lcd lcd;
HX711 tenzo;
static Button but_up(BUTTON_UP), but_down(BUTTON_DOWN), but_sel(BUTTON_SELECT);
Servo servo[6];

static uint32_t print_time = 0;

void setup() {
  Serial.begin(9600);

  readSettingFromEEPROM();

  but_up.init();
  but_down.init();
  but_sel.init();

  lcd.init();

  for(int i = 0; i < 6; i++) {
    servo[i].attach(SERVO_PIN[i]);
    servo[i].write(0);
    delay(10);
  }
  delay(100);
  // delay(500);
  // for(int i = 0; i < 6; i++) {
  //   servo[i].detach();
  // }

  uiInit();

  tenzo.begin(TENZO_DT, TENZO_CK, 64);
  tenzo.set_scale();
  tenzo.tare();
  tenzo.set_scale(TENZO_SCALE);

  delay(100);
}

void loop() {
  static uint8_t have_change_flag = 1;

  // Serial.print(digitalRead(BUTTON_SELECT));
  // Serial.print(digitalRead(BUTTON_UP));
  // Serial.println(digitalRead(BUTTON_DOWN));

  if(but_up.checkClick()) {
    have_change_flag = 1;
    changeMenuPos(1);
  }
  if(but_down.checkClick()) {
    have_change_flag = 1;
    changeMenuPos(-1);
  }
  if(but_sel.checkClick()) {
    have_change_flag = 1;
    changeMenuPos(0);
  }

  if(have_change_flag && millis() - print_time >= PRINT_TIME) {
    have_change_flag = 0;
    printMenu();
    print_time = millis();
  }

  delay(1);
}
