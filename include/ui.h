#ifndef UI_H
#define UI_H

#include <Arduino.h>

// #define PORTION_POS 2
// #define MASS_POS 3

// #define PORTION 50

#define CURSOR_SIGN '\x13' // ->
#define CURSOR_VAR_SIGN '\x1B' // >_

void uiInit();
void changeMenuPos(int state);
void printMenu();

enum FieldType {
    NAME_FIELD = 0,
    GO_FIELD,
    VAR_FIELD
};

enum MenuId {
    MAIN_MENU_ID = 0,
    SELECT_MENU_ID,
    PROCCES_MENU_ID,
    SETTINGS_MENU_ID,
    CHANGE_MENU_CONTAINER_NAME
};

struct Field {
    char text[20];
    FieldType type; 
    union {
        MenuId menu_id;
        int val;
    } data;

    Field(const char* new_text): type(NAME_FIELD) {
        strncpy(text, new_text, 20);
        data.val = 0;
    }
    Field(const char* new_text, MenuId menu_id): type(GO_FIELD) {
        strncpy(text, new_text, 20);
        data.menu_id = menu_id;
    }
    Field(const char* new_text, int val): type(VAR_FIELD) {
        strncpy(text, new_text, 20);
        data.val = val;
    }
};

struct MenuFields {
    MenuId menu_id;
    Field *fields;
    uint8_t size;
};

#endif