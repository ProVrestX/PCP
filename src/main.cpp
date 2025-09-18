#include <Arduino.h>
#include "pinout.h"
#include "defines.h"

#include "LiquidCrystal_I2C.h"
#include "lcd.h"
#include "button.h"
#include "ui.h"
#include "eeprom.h"

Lcd lcd;
Button but_up(BUTTON_UP), but_down(BUTTON_DOWN), but_sel(BUTTON_SELECT);

uint32_t print_time = 0;
uint32_t button_time = 0;

uint8_t button_flag = 0;
bool select_flag = 0;
uint8_t pos = 0;

void setup() {
  Serial.begin(9600);

  readSettingFromEEPROM();

  but_up.init();
  but_down.init();
  but_sel.init();

  lcd.init();

  uiInit();

  delay(500);

  // printMenu();
}

void loop() {
  static uint8_t have_change_flag = 1;

  if(but_up.checkClick()) {
    if(pos < 255) pos++;
    have_change_flag = 1;
    changeMenuPos(1);
  }
  if(but_down.checkClick()) {
    if(pos > 0) pos--;
    have_change_flag = 1;
    changeMenuPos(-1);
  }
  if(but_sel.checkClick()) {
    select_flag = !select_flag;
    have_change_flag = 1;
    changeMenuPos(0);
  }

  if(have_change_flag && millis() - print_time >= PRINT_TIME) {
    have_change_flag = 0;

    printMenu();

    // char text_tmp[21] = {};
    // lcd.lcdClearText();
    // sprintf(text_tmp, "Pos: %d", pos);
    // lcd.lcdSetLineText(text_tmp, 0);
    // sprintf(text_tmp, "Select: %d", select_flag);
    // lcd.lcdSetLineText(text_tmp, 1);
    // sprintf(text_tmp, "%c%c%c", 19, 20, '<');
    // lcd.lcdSetLineText(text_tmp, 3);
    // lcd.lcdPrint();

    // Serial.print("B_up: "); Serial.println(but_up.getState());
    // Serial.print("B_dn: "); Serial.println(but_down.getState());
    // Serial.print("B_sl: "); Serial.println(but_sel.getState());
    // Serial.println();
    print_time = millis();
  }
}
