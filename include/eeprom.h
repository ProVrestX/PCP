#ifndef EEPROM_H
#define EEPROM_H

#include "Arduino.h"

struct Settings {
    uint8_t portion;
};

extern Settings settings;

#endif