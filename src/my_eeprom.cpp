#include <EEPROM.h>
#include "my_eeprom.h"

Settings settings;

void saveSettingsInEEPROM() {
    EEPROM.put(0, settings);
}

void readSettingFromEEPROM() {
    EEPROM.get(0, settings);
}

// void eepromWrite(Settings &settings) {
//     EEPROM.put(0, settings);
// }

// void eepromRead(Settings &settings) {
//     EEPROM.get(0, settings);
// }
