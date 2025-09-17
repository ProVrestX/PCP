#ifndef LCD_H
#define LCD_H

#include "LiquidCrystal_I2C.h"

class Lcd {
public:
    Lcd(): lcd(0x38, 20, 4) {};
    int lcdInit();
    void lcdClear();
    void lcdSetLineText(const char *text, uint8_t line);
    void lcdClearLineText(uint8_t line);
    void lcdClearText();
    void lcdPrint();

private:
    LiquidCrystal_I2C lcd;
    char lcd_text[4][21];
};

#endif