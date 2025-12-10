#include <Arduino.h>
#include "LiquidCrystal_I2C.h"
#include "lcd.h"

int Lcd::init() {
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Start");
  lcd.setCursor(0, 1);
  lcd.print("0");
  lcd.setCursor(0, 2);
  lcd.print(" 1");
  lcd.setCursor(0, 3);
  lcd.print("  2");

//   for(int i = 0; i < 80; i++) {
//     lcd.setCursor(i%20, i/20);
//     lcd.write(i);
//   }

  clearText();

  return 0;
}

void Lcd::clear() {
    lcd.clear();
    clearText();
    lcd.setCursor(0,0);
}

void Lcd::setLineText(const char *text, uint8_t line) {
    if(text == NULL) {
        clearLineText(line);
        return;
    }

    for(int i = 0; i < 20; i++) {
        if(text[i] == 0) {
            memset(&lcd_text[line][i], ' ', 20-i);
            break;
        }
        lcd_text[line][i] = text[i];
    }
}

void Lcd::setHalfLineText(const char *text, uint8_t line) {
    if(text == NULL) {
        clearLineText(line);
        return;
    }

    for(int i = 0; i < 10; i++) {
        if(text[i] == 0) {
            memset(&lcd_text[line][i], ' ', 10-i);
            break;
        }
        lcd_text[line][i] = text[i];
    }
}

void Lcd::clearLineText(uint8_t line) {
    lcd_text[line][0] = 0;
}

void Lcd::clearText() {
    for(int i = 0; i < 4; i++) {
        clearLineText(i);
    }
}

void Lcd::print() {
    lcd.clear();
    // Serial.println();
    for(int i = 0; i < 4; i++) {
        lcd_text[i][20] = 0;
        lcd.setCursor(0, i);
        lcd.print(lcd_text[i]);
        // Serial.println(lcd_text[i]);
    }
}