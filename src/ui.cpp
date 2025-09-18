#include "ui.h"

const uint8_t MAIN_MENU_SIZE = 7;
Field main_menu[MAIN_MENU_SIZE] = {
    {"1", SELECT_MENU_ID},
    {"2", SELECT_MENU_ID},
    {"3", SELECT_MENU_ID},
    {"4", SELECT_MENU_ID},
    {"5", SELECT_MENU_ID},
    {"6", SELECT_MENU_ID},
    {"Settings", SETTINGS_MENU_ID}
};

const uint8_t SELECT_MENU_SIZE = 5;
Field select_menu[SELECT_MENU_SIZE] = {
    {"Select"},
    {"<Back>", MAIN_MENU_ID},
    {"Portion: %d", (int)0},
    {"Mass: %dg", (int)0},
    {"<Ok>", MAIN_MENU_ID}
};

MenuFields menu_fields[] = {
    {MAIN_MENU_ID, main_menu, MAIN_MENU_SIZE},
    {SELECT_MENU_ID, select_menu, SELECT_MENU_SIZE}
};

MenuId menu = MAIN_MENU_ID;
MenuFields *current_menu = &menu_fields[(int)menu];

bool select_var_flag = 0;
uint8_t cursor_pos = 0;
uint8_t print_pos = 0;

static void changeMenu();
static void goToSelect();

void changeMenuPos(int state) {
    Field &current_field = current_menu->fields[cursor_pos];

    if(state == 0) { // Select
        if(current_field.type == GO_FIELD) {
            menu = current_field.data.menu_id;
            current_menu = &menu_fields[(int)menu];
            changeMenu();
        }
        else if(current_field.type == VAR_FIELD) {
            select_var_flag = !select_var_flag;
        }
    }
    else if(state == 1) { // +
        if(select_var_flag == false) {
            if(cursor_pos < current_menu->size - 1) {
                cursor_pos++;
                if(cursor_pos - print_pos == 3 && print_pos < current_menu->size - 4) {
                    print_pos++;
                }
            }
        }
        else {
            if(menu == SELECT_MENU_ID && cursor_pos == PORTION_POS) {
                current_field.data.val++; // Добавить ограничение
                current_menu->fields[MASS_POS].data.val = current_field.data.val * 50; // <-- PORTION
            }
            else if(menu == SELECT_MENU_ID && cursor_pos == 3) {
                current_field.data.val += 5;
            }
        }
    }
    else if(state == -1) { // -
        if(select_var_flag == false) {
            if(cursor_pos > 0) {
                cursor_pos--;
                if(cursor_pos - print_pos == 0 && print_pos > 0) {
                    print_pos--;
                }
            }
        }
        else {
            if(menu == SELECT_MENU_ID && cursor_pos == PORTION_POS) {
                current_field.data.val--; // Добавить ограничение
                current_menu->fields[MASS_POS].data.val = current_field.data.val * 50; // <-- PORTION
            }
            else if(menu == SELECT_MENU_ID && cursor_pos == 3) {
                current_field.data.val -= 5;
            }
        }
    }

    Serial.print("menu: "); Serial.println((int)menu);
    Serial.print("select_var_flag: "); Serial.println(select_var_flag);
    Serial.print("cursor_pos: "); Serial.println(cursor_pos);
    Serial.print("print_pos: "); Serial.println(print_pos);
    Serial.print("type: "); Serial.println((int)current_menu->fields[cursor_pos].type);
    Serial.println();
}

void printMenu() {
    
}

static void changeMenu() {
    cursor_pos = 0;
    print_pos = 0;
    if(menu == SELECT_MENU_ID) {
        goToSelect();
    }
}

static void goToSelect() {
    select_menu[PORTION_POS].data.val = 0;
    select_menu[MASS_POS].data.val = 0;
}
