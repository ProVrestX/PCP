#include "HX711.h"
#include "Servo.h"

#include "process.h"
#include "lcd.h"

extern Lcd lcd;
extern HX711 tenzo;
extern Servo servo[6];

void process(uint8_t item, int16_t mass_target) {

    if(mass_target == 0) {
        lcd.clear();
        lcd.setLineText(" Mass must be > 0", 1);
        lcd.print();

        delay(1000);
        return;
    }

    lcd.clear();
    lcd.setLineText("     In process     ", 1);
    lcd.setLineText("     <        >     ", 2);
    lcd.print();

    int16_t mass = 0;
    char text[21] = {};
    uint32_t print_time = 0;
    tenzo.tare(3);
    servo[item].write(10);
    while(mass < mass_target) {
        mass = tenzo.get_units()*0.0353;
        if(millis() - print_time > 200) {
            sprintf(text, " Current mass: %3d", mass);
            lcd.setLineText(text, 2);
            lcd.print();
            print_time = millis();
        }
        // Serial.println(mass);
        // delay(50);
    }
    servo[item].write(0);

    // delay(1000);

    // lcd.setLineText("     <------  >     ", 2);
    // lcd.print();

    // delay(1000);

    lcd.clear();
    lcd.setLineText("      -- OK --      ", 1);
    lcd.print();

    delay(500);
}