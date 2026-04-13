#ifndef MENU_H
#define MENU_H

#include <float.h>
#include <raylib.h>

typedef enum
{
    DOUBLE, INT
}data_type_t;

typedef enum
{
    MENU_MIN = 1, MENU_MAX = 1<<1, MENU_INC = 1<<2, MENU_DEC = 1<<3, MENU_RESET_VALUE = 1<<4, MENU_WRAP_AROUND = 1<<5, MENU_KEEP_PRESSED = 1<<6
}attribute_flag;

typedef union 
{
    double d;
    int i;
}value_t;

typedef struct
{
    double min, max;
    double inc, dec;
    value_t reset_value;
    bool wrap_around, keep_pressed;
}value_attributes_t;

typedef struct
{
    char *name;

    data_type_t value_type;
    value_t value;
    
    value_attributes_t attributes;
}value_entry_t;

typedef struct
{
    KeyboardKey increment, decrement, next, back;
}keybinds_t;

typedef struct
{
    int value_i;

    int value_count;
    int value_capacity;
    value_entry_t *values;

    // index by data_type_t enum
    value_attributes_t *defaults;

    keybinds_t keybinds;
}menu_t;

void init_menu(menu_t *menu, int value_capacity);
void add_value(menu_t *menu, value_t val, char *name, data_type_t value_type);
void add_value_ex(menu_t *menu, value_t val, char *name, data_type_t value_type, value_attributes_t atrributes);
void draw_menu(menu_t *menu, int x, int y, int font_size, Color c);
void update_menu(menu_t *menu);
void destroy_menu(menu_t *menu);
int remove_value(menu_t *menu, char *name);
int modify_atributes(menu_t *menu, char *name, value_attributes_t attribute);

#endif