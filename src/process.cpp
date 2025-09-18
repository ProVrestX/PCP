#include "process.h"
#include "lcd.h"

extern Lcd lcd;

void process(uint8_t item, uint16_t mass) {
    if(mass == 0) {
        lcd.clear();
        lcd.setLineText(" Mass must be >0", 1);
        lcd.print();

        delay(1000);
        return;
    }

    lcd.clear();
    lcd.setLineText("     In process     ", 1);
    lcd.setLineText("     <---     >     ", 2);
    lcd.print();

    delay(1000);

    lcd.setLineText("     <------  >     ", 2);
    lcd.print();

    delay(1000);

    lcd.clear();
    lcd.setLineText("      -- OK --      ", 1);
    lcd.print();

    delay(500);
}