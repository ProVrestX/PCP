#ifndef MY_EEPROM_H
#define MY_EEPROM_H

#include <Arduino.h>
// #include <EEPROM.h>

struct Settings {
    uint8_t portion;
};

extern Settings settings;

void saveSettingsInEEPROM();
void readSettingFromEEPROM();

#endif