#include "ui.h"
#include "lcd.h"
#include "my_eeprom.h"
#include "process.h"

extern Lcd lcd;

// uint8_t portion = PORTION;

typedef struct {
    unsigned int corner = 0;
    unsigned int portino_mass = 0;
    char cereal_name[21] = "None selected";
} CONTAINERS_DATA;

typedef struct {
    const char names[10][19] = {"Rice", "Oats", "Buckwheat", 
                                "Pearl Barley", "Millet", "Green Bean", 
                                "Noodles", "Pasta", "Kuskus", "Bulgur"};
} NAMES;

static const uint8_t MAIN_MENU_SIZE = 7;
static Field main_menu[MAIN_MENU_SIZE] = {
    {"1", SELECT_MENU_ID},
    {"2", SELECT_MENU_ID},
    {"3", SELECT_MENU_ID},
    {"4", SELECT_MENU_ID},
    {"5", SELECT_MENU_ID},
    {"6", SELECT_MENU_ID},
    // {"None selected", SELECT_MENU_ID},
    {"Settings", SETTINGS_MENU_ID}
};

static const uint8_t CHANGE_MENU_SIZE = 6;
static Field change_menu[CHANGE_MENU_SIZE] = {
    {"1", SELECT_MENU_ID},
    {"2", SELECT_MENU_ID},
    {"3", SELECT_MENU_ID},
    {"4", SELECT_MENU_ID},
    {"5", SELECT_MENU_ID},
    {"6", SELECT_MENU_ID}
};

static const uint8_t SELECT_MENU_SIZE = 6;
static Field select_menu[SELECT_MENU_SIZE] = {
    {"Select"},
    {"<Back>", MAIN_MENU_ID},
    {"Portion: %d", 0},
    {"Mass: %dg", 0},
    {"Angle: %s", 0},
    {"<Ok>", PROCCES_MENU_ID}
};
static uint8_t select_portion_pos = 0, select_mass_pos = 0, select_angle_pos = 0;
char angles[3][7] = {"LOW", "MEDIUM", "HIGH"};

static const uint8_t SETTINGS_MENU_SIZE = 3;
static Field settings_menu[SETTINGS_MENU_SIZE] = {
    {"Settings"},
    {"Portion: %dg", 0},
    {"<Ok>", MAIN_MENU_ID}
};
static uint8_t settings_portion_pos = 0;

static MenuFields menu_fields[] = {
    {MAIN_MENU_ID, main_menu, MAIN_MENU_SIZE},
    {SELECT_MENU_ID, select_menu, SELECT_MENU_SIZE},
    {PROCCES_MENU_ID, NULL, 0},
    {SETTINGS_MENU_ID, settings_menu, SETTINGS_MENU_SIZE},
    {CHANGE_MENU_CONTAINER_NAME, change_menu, CHANGE_MENU_SIZE}
};

static MenuId menu = MAIN_MENU_ID;
static MenuFields *current_menu = &menu_fields[(int)menu];

static bool select_var_flag = 0;
static uint8_t select_item = 0;
static uint8_t cursor_pos = 0;
static uint8_t print_pos = 0;

static void changeMenu();
static void goToSelect();
static void changeVar(Field &current_field, int state);
static void saveSettings();

void uiInit() {
    MenuFields *tmp_menu = &menu_fields[(int)SELECT_MENU_ID];
    
    for(int i = 0; i < SELECT_MENU_SIZE; i++) {
        if(select_portion_pos == 0 && strncmp(tmp_menu->fields[i].text, "Portion", 7) == 0) {
            select_portion_pos = i;
        }
        else if(select_mass_pos == 0 && strncmp(tmp_menu->fields[i].text, "Mass", 4) == 0) {
            select_mass_pos = i;
        }
        else if(select_angle_pos == 0 && strncmp(tmp_menu->fields[i].text, "Angle", 5) == 0) {
            select_angle_pos = i;
        }

        if(select_portion_pos != 0 && select_mass_pos != 0 && select_angle_pos != 0) {
            break;
        }
    }

    tmp_menu = &menu_fields[(int)SETTINGS_MENU_ID];
    for(int i = 0; i < SETTINGS_MENU_SIZE; i++) {
        if(settings_portion_pos == 0 && strncmp(tmp_menu->fields[i].text, "Portion", 7) == 0) {
            settings_portion_pos = i;
            tmp_menu->fields[i].data.val = settings.portion;
        }

        if(settings_portion_pos != 0) {
            break;
        }
    }
}

void changeMenuPos(int state) {
    Field &current_field = current_menu->fields[cursor_pos];

    if(state == 0) { // Select
        if(current_field.type == GO_FIELD) {
            if(menu == SETTINGS_MENU_ID) {
                saveSettings();
            }
            menu = current_field.data.menu_id;
            current_menu = &menu_fields[(int)menu];
            changeMenu();
        }
        else if(current_field.type == VAR_FIELD) {
            select_var_flag = !select_var_flag;
        }
    }
    else if(state == 1) { // /\ //
        if(select_var_flag == false) {
            if(cursor_pos > 0 && current_menu->fields[cursor_pos-1].type != NAME_FIELD) {
                cursor_pos--;
                if(cursor_pos - print_pos == 0 && print_pos > 0) {
                    print_pos--;
                }
            }
        }
        else {
            changeVar(current_field, state);
        }
    }
    else if(state == -1) { // \/ //
        if(select_var_flag == false) {
            if(cursor_pos < current_menu->size - 1) {
                cursor_pos++;
                if(cursor_pos - print_pos == 3 && print_pos < current_menu->size - 4) {
                    print_pos++;
                }
            }
        }
        else {
            changeVar(current_field, state);
        }
    }

    // printMenu();

    // Serial.print("menu: "); Serial.println((int)menu);
    // Serial.print("select_var_flag: "); Serial.println(select_var_flag);
    // Serial.print("cursor_pos: "); Serial.println(cursor_pos);
    // Serial.print("print_pos: "); Serial.println(print_pos);
    // Serial.print("type: "); Serial.println((int)current_menu->fields[cursor_pos].type);
    // Serial.println();
}

void changeContainerContent() {
    char text[21] = {};

//  Greatings speach
    lcd.clear ();
    lcd.setLineText (" Select container ", 2);
    lcd.setLineText (" You want to edit ", 3);

    delay (5000);

    lcd.clear ();

//  Print numbers
    Field &current_field = current_menu->fields[print_pos];
    char cursor_char = 0;

    for (int i = 0; i < 4; i++) {
        current_field = current_menu->fields[print_pos + i];
        cursor_char = (i == cursor_pos - print_pos)? ((select_var_flag)? CURSOR_VAR_SIGN: CURSOR_SIGN): ' ';
        
        snprintf(text, 21, "%c%s", cursor_char, current_field.text);

        lcd.setLineText(text, i);
    }


}

void printMenu() {
    char text[21] = {};

    for(int i = 0; i < 4; i++) {
        if(i >= current_menu->size) {
            lcd.clearLineText(i);
            continue;
        }

        Field &current_field = current_menu->fields[print_pos+i];
        char cursor_char = (i == cursor_pos - print_pos)? ((select_var_flag)? CURSOR_VAR_SIGN: CURSOR_SIGN): ' ';

        if(current_field.type == VAR_FIELD) {
            char tmp_text[21] = {};

            if(print_pos+i == select_portion_pos || print_pos+i == select_mass_pos)
                snprintf(tmp_text, 21, current_field.text, current_field.data.val);
            else if(print_pos+i == select_angle_pos)
                snprintf(tmp_text, 21, current_field.text, angles[current_field.data.val]);

            snprintf(text, 21, "%c%s", cursor_char, tmp_text);
        } 
        else if(menu == SELECT_MENU_ID && current_field.type == NAME_FIELD) {
            snprintf(text, 21, "%c%s %d", cursor_char, current_field.text, select_item);
        }
        else {
            snprintf(text, 21, "%c%s", cursor_char, current_field.text);
        }

        lcd.setLineText(text, i);
    }

    lcd.print();
}

static void changeMenu() {
    if(menu == SELECT_MENU_ID) {
        goToSelect();
    }
    else if(menu == PROCCES_MENU_ID) {
        uint16_t select_mass = menu_fields[SELECT_MENU_ID].fields[select_mass_pos].data.val;
        uint8_t select_angle = menu_fields[SELECT_MENU_ID].fields[select_angle_pos].data.val;
        process(select_item, select_mass, (select_angle+1)*10);
        menu = MAIN_MENU_ID;
        current_menu = &menu_fields[(int)menu];
    }

    if(current_menu->fields[0].type == NAME_FIELD) {
        cursor_pos = 1;
    }
    else {
        cursor_pos = 0;
    }

    print_pos = 0;
}

static void goToSelect() {
    select_item = cursor_pos;
    select_menu[select_portion_pos].data.val = 0;
    select_menu[select_mass_pos].data.val = 0;
    select_menu[select_angle_pos].data.val = 0;
}

static void changeVar(Field &current_field, int state) {
    if(state == 1 || current_field.data.val > 0) {
        if(menu == SELECT_MENU_ID && cursor_pos == select_portion_pos) {
            current_field.data.val += 1*state;
            current_menu->fields[select_mass_pos].data.val = current_field.data.val * settings.portion;
        }
        else if(menu == SELECT_MENU_ID && cursor_pos == select_mass_pos) {
            current_field.data.val += 5*state;
        }
        else if(menu == SELECT_MENU_ID && cursor_pos == select_angle_pos) {
            if(current_field.data.val < 2 || state == -1)
                current_field.data.val += 1*state;
        }
        else if(menu == SETTINGS_MENU_ID && cursor_pos == settings_portion_pos) {
            current_field.data.val += 5*state;
        }
    }
}

static void saveSettings() {
    settings.portion = menu_fields[SETTINGS_MENU_ID].fields[settings_portion_pos].data.val;
    saveSettingsInEEPROM();
}
