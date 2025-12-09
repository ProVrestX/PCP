#include "button.h"


Button::Button(uint8_t pin): pin(pin) {
}

void Button::init() {
    pinMode(pin, INPUT_PULLUP);
}

uint8_t Button::getState() {

    uint8_t button_read = digitalRead(pin);

    if(read_prev != button_read) {
        change_time = millis();
    }
    else if(press_flag != (!button_read) && (millis() - change_time) >= CHANGE_TIMEOUT) {
        press_flag = !button_read;
    }

    read_prev = button_read;

    return press_flag;
}

uint8_t Button::checkChange() {
    uint8_t button_state = getState();

    if(button_state != state_prev) {
        state_prev = button_state;
        return 1;
    }

    return 0;
}

uint8_t Button::checkClick() {
    return checkChange() && getState();
}

