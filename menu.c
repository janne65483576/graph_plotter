#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include <float.h>
#include <limits.h>

#include <raylib.h>
#include "menu.h"

void init_menu(menu_t *menu, int value_capacity)
{
    if (value_capacity < 0)
    {
        printf("Value capacity is not allowed to be equal or lower than zero\n");
        return;
    }

    if (value_capacity == 0)
    {
        // default capacity
        value_capacity = 10;
    }

    menu->defaults = malloc(sizeof(value_attributes_t) * 2);
    
    menu->defaults[DOUBLE] = (value_attributes_t)
    {
        .min = DBL_MIN,
        .max = DBL_MAX,
        .inc = 1,
        .dec = 1,
        .reset_value = 0.0f,
        .wrap_around = false,
        .keep_pressed = false
    };

    menu->defaults[INT] = (value_attributes_t)
    {
        .min = INT_MIN,
        .max = INT_MAX,
        .inc = 1,
        .dec = 1,
        .reset_value = 0,
        .wrap_around = false,
        .keep_pressed = false
    };

    menu->keybinds = (keybinds_t)
    {
        .increment = KEY_UP,
        .decrement = KEY_DOWN,
        .next = KEY_LEFT,
        .back = KEY_RIGHT
    };

    menu->value_count    = 0;
    menu->value_i        = 0;

    menu->value_capacity = value_capacity;
    menu->values = malloc(menu->value_capacity * sizeof(value_entry_t));
}

void add_value(menu_t *menu, value_t val, char *name, data_type_t value_type)
{
    value_entry_t new_value = {
        .name = strdup(name),
        .value_type = value_type,
        .attributes = menu->defaults[value_type]
    };

    switch (value_type)
    {
        case DOUBLE:
            new_value.value.d = val.d;
            break;

        case INT:
            new_value.value.i = val.i;
            break;
        break;
    }

    if (menu->value_capacity <= menu->value_count)
    {
        menu->value_capacity *= 2;
        menu->values = realloc(menu->values, menu->value_capacity * sizeof(value_entry_t));
    }

    menu->values[menu->value_count++] = new_value;
}

void add_value_ex(menu_t *menu, value_t val, char *name, data_type_t value_type, value_attributes_t attributes)
{
    value_entry_t new_value = {
        .name = strdup(name),
        .value_type = value_type,
        .attributes = attributes
    };

    switch (value_type)
    {
        case DOUBLE:
            new_value.value.d = val.d;
            break;

        case INT:
            new_value.value.i = val.i;
            break;
        break;
    }

    if (menu->value_capacity <= menu->value_count)
    {
        menu->values = realloc(menu->values, menu->value_capacity * 2 * sizeof(value_entry_t));
        menu->value_capacity *= 2;
    }

    menu->values[menu->value_count++] = new_value;
}

void draw_menu(menu_t *menu, int x, int y, int font_size, Color c)
{
    switch (menu->values[menu->value_i].value_type)
    {
        case DOUBLE:
            DrawText(TextFormat("%s: %.3f", menu->values[menu->value_i].name, menu->values[menu->value_i].value.d), x, y, font_size, c);
            break;

        case INT:
            DrawText(TextFormat("%s: %d", menu->values[menu->value_i].name, menu->values[menu->value_i].value.i), x, y, font_size, c);
            break;
    }
}

void update_menu(menu_t *menu)
{
    if (IsKeyPressed(menu->keybinds.next))
    {
        menu->value_i = (menu->value_i + 1) % menu->value_count;
    }

    if (IsKeyPressed(menu->keybinds.back))
    {
        menu->value_i = (menu->value_i + menu->value_count - 1) % menu->value_count;
    }

    if (IsKeyPressed(menu->keybinds.increment))
    {
        switch (menu->values[menu->value_i].value_type)
        {
        case DOUBLE:
            menu->values[menu->value_i].value.d += menu->values[menu->value_i].attributes.inc;
            break;

        case INT:
            menu->values[menu->value_i].value.i += menu->values[menu->value_i].attributes.inc;
            break;
        }
    }

    if (IsKeyPressed(menu->keybinds.decrement))
    {
        switch (menu->values[menu->value_i].value_type)
        {
        case DOUBLE:
            menu->values[menu->value_i].value.d -= menu->values[menu->value_i].attributes.dec;
            break;

        case INT:
            menu->values[menu->value_i].value.i -= menu->values[menu->value_i].attributes.dec;
            break;
        }
    }
}

void destroy_menu(menu_t *menu)
{
    for (int i = 0; i < menu->value_count; i++)
    {
        free(menu->values[i].name);
    }
    free(menu->values);
    free(menu->defaults);
}

int get_value_entry(menu_t *menu, char *name)
{
    for (int value_i = 0; value_i < menu->value_count; value_i++)
    {
        if (strcmp(menu->values[value_i].name, name) == 0)
        {
            return value_i;
        }
    }

    return -1;
}

int remove_value(menu_t *menu, char *name)
{
    int value_i;

    if ((value_i = get_value_entry(menu, name)) == -1)
    {
        return -1;
    }

    if (menu->value_count == 1)
    {
        return -1;
    }

    free(menu->values[value_i].name);

    // move all entrys one place for
    for(int i = value_i + 1; i < menu->value_count; i++)
    {
        menu->values[i - 1] = menu->values[i];
    }

    menu->value_count--;

    if (menu->value_i >= menu->value_count)
    {
        menu->value_i = menu->value_count - 1;
    }

    return 0;
}

int modify_atributes(menu_t *menu, char *name, value_attributes_t attributes)
{
    int value_i;

    if ((value_i = get_value_entry(menu, name)) == -1)
    {
        return -1;
    }

    menu->values[value_i].attributes = attributes;
    
    return 0;
}

void reset_values(menu_t *menu)
{
    for (int i = 0; i < menu->value_count; i++)
    {
        menu->values[i].value = menu->values[i].attributes.reset_value;
    }
}

int modify_single_atributes(menu_t *menu, char *name, attribute_flag flag, double attribute)
{
    int value_i = value_i = get_value_entry(menu, name);

    if (value_i == -1)
    {
        return -1;
    }

    value_attributes_t *value_attributes = &menu->values[value_i].attributes;
    
    switch(flag)
    {
        case(MENU_MIN):
            value_attributes->min = attribute;
            break;

        case(MENU_MAX):
            value_attributes->max = attribute;
            break;
        
        case(MENU_INC):
            value_attributes->inc = attribute;
            break;
        
        case(MENU_DEC):
            value_attributes->dec = attribute;
            break;

        case(MENU_RESET_VALUE):
            if (menu->values[value_i].value_type == DOUBLE)
            {
                value_attributes->reset_value = (value_t){.d = attribute};
            }else
            {
                value_attributes->reset_value = (value_t){.i = (int)attribute};
            }
            break;
        
        case(MENU_WRAP_AROUND):
            if(attribute != 0 || attribute != 1)
            {
                return -1;
            }

            value_attributes->wrap_around = attribute;
            break;
        
        case(MENU_KEEP_PRESSED):
            if(attribute != 0 || attribute != 1)
            {
                return -1;
            }

            value_attributes->keep_pressed = attribute;
            break;
    }
    return 0;
}