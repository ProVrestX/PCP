#ifndef LCD_H
#define LCD_H

#include "LiquidCrystal_I2C.h"

class Lcd {
public:
    Lcd(): lcd(0x38, 20, 4) {};
    int init();
    void clear();
    void setLineText(const char *text, uint8_t line);
    void setHalfLineText(const char *text, uint8_t line);
    void clearLineText(uint8_t line);
    void clearText();
    void print();

private:
    LiquidCrystal_I2C lcd;
    char lcd_text[4][21];
};

#endif