#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

#define CHANGE_TIMEOUT 1

class Button {
public:
    Button(uint8_t pin): pin(pin) {};
    void init();
    uint8_t getPin() {return pin; }
    uint8_t getState();
    uint8_t checkChange();

private:
    uint8_t pin;

    uint32_t change_time = 0;
    bool press_flag = 0;
    uint8_t read_prev = 0;
    uint8_t state_prev = 0;

};

#endif