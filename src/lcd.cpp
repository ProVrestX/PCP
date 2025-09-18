#include "LiquidCrystal_I2C.h"
#include "lcd.h"

int Lcd::lcdInit() {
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

  lcdClearText();

  return 0;
}

void Lcd::lcdClear() {
    lcd.clear();
    lcd.setCursor(0,0);
}

void Lcd::lcdSetLineText(const char *text, uint8_t line) {
    if(text == NULL) {
        lcdClearLineText(line);
        return;
    }

    for(int i = 0; i < 20; i++) {
        lcd_text[line][i] = text[i];
        if(text[i] == 0) break;
    }
}

void Lcd::lcdClearLineText(uint8_t line) {
    lcd_text[line][0] = 0;
}

void Lcd::lcdClearText() {
    for(int i = 0; i < 4; i++) {
        lcdClearLineText(i);
    }
}

void Lcd::lcdPrint() {
    lcd.clear();
    for(int i = 0; i < 4; i++) {
        lcd_text[i][20] = 0;
        lcd.setCursor(0, i);
        lcd.print(lcd_text[i]);
    }
}