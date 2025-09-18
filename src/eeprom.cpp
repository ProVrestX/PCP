#include <EEPROM.h>
#include "eeprom.h"

void eepromWrite(Settings &settings) {
    EEPROM.put(0, settings);
}

void eepromRead(Settings &settings) {
    EEPROM.get(0, settings);
}
