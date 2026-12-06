#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

enum Button_Type {
    APPEND,     /*0*/
    MULTIPLY,   /*1*/
    DIVIDE,     /*2*/
    REPLACE,    /*3*/
    OCT,        /*4*/
    BKSP,       /*5*/
    COUNT_OF_BUTTON_TYPES
};

struct Button {
    enum Button_Type type;
    struct Asm_String_View sv;
};

struct Buttons {
    size_t capacity;
    size_t length;
    struct Button *elements;
};

enum Button_Type get_button_type(struct Asm_String_View button)
{
    if (0 == asm_string_view_compare_CLIT(button, "oct")) {
        return OCT;
    } else if (0 == asm_string_view_compare_CLIT(button, "bksp")) {
        return BKSP;
    } else if (button.elements[0] == '*') {
        return MULTIPLY;
    } else if (button.elements[0] == '/') {
        return DIVIDE;
    }

    (void)asm_string_view_to_size_t(&button, 10);
    if (button.length == 0) {
        return APPEND;
    } else {
        return REPLACE;
    }
}

struct Display {
    struct Asm_String_Builder sb;
    size_t value;
};

void update_display(struct Display *disp, struct Button button)
{
    ASM_ASSERT(disp);

    switch (button.type)
    {
        case APPEND:
        {
            if (disp->value == 0) {
                disp->sb.length = 0;
            }
            asm_string_builder_append_string_view(&disp->sb, button.sv);
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(disp->sb);
            disp->value = asm_string_view_to_size_t(&temp, 10);
        } break;
        case MULTIPLY:
        {
            asm_string_view_chop_by_delimiter(&button.sv, '*');
            size_t multiplier = asm_string_view_to_size_t(&button.sv, 10);
            disp->value *= multiplier;
            ASM_FREE(disp->sb.elements);
            disp->sb = asm_size_t_to_string_builder(disp->value, 10);
        } break;
        case DIVIDE:
        {
            asm_string_view_chop_by_delimiter(&button.sv, '/');
            size_t divider = asm_string_view_to_size_t(&button.sv, 10);
            disp->value /= divider;
            ASM_FREE(disp->sb.elements);
            disp->sb = asm_size_t_to_string_builder(disp->value, 10);
        } break;
        case REPLACE:
        {
            struct Asm_String_View A_value = asm_string_view_chop_by_delimiter(&button.sv, '-');
            asm_string_view_consume(&button.sv, 1);
            struct Asm_String_View B_value = button.sv;
            asm_string_builder_replace_str1_with_str2(&disp->sb, A_value.elements, A_value.length, B_value.elements, B_value.length);
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(disp->sb);
            disp->value = asm_string_view_to_size_t(&temp, 10);
        } break;
        case OCT:
        {
            struct Asm_String_View sv = asm_string_view_get_from_string_builder(disp->sb);
            ASM_FREE(disp->sb.elements);
            disp->sb = asm_size_t_to_string_builder(disp->value, 8);
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(disp->sb);
            disp->value = asm_string_view_to_size_t(&temp, 10);
        } break;
        case BKSP:
        {
            if (disp->sb.length == 1) {
                disp->sb.elements[0] = '0';
            } else {
                disp->sb.length--;
            }
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(disp->sb);
            disp->value = asm_string_view_to_size_t(&temp, 10);
        } break;
    }
}

void display_print(struct Display disp)
{
    printf("\"%.*s\"\n%zu\n", (int)disp.sb.length, disp.sb.elements, disp.value);
}

#define NUM_OF_BUTTON_INDEXES 3
size_t get_display_value(struct Buttons buttons, size_t *button_indexes, size_t button_indexes_length)
{
    struct Display disp = {0};
    ada_init_array(char, disp.sb);
    ada_append(char, disp.sb, '0');
    disp.value = 0;

    for (size_t i = 0; i < button_indexes_length; i++) {
        update_display(&disp, buttons.elements[button_indexes[i]]);
    }

    size_t value = disp.value;
    ASM_FREE(disp.sb.elements);

    return value;
}

static int compare_size_t(const void *lhs, const void *rhs)
{
    size_t a = *(const size_t *)lhs;
    size_t b = *(const size_t *)rhs;
    return (a > b) - (a < b);
}

int main()
{
    // struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input1.txt");
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../input.txt");
    struct Asm_String_View sv_file = asm_string_view_get_from_string_builder(sb);

    struct Buttons buttons = {0};
    ada_init_array(struct Button, buttons);

    for (; sv_file.length; ) {
        struct Asm_String_View line = asm_string_view_chop_by_delimiter(&sv_file, '\n');
        for (; line.length; ) {
            struct Asm_String_View temp = asm_string_view_chop_by_delimiter(&line, '[');
            temp = asm_string_view_chop_by_delimiter(&line, ']');
            // asm_string_view_print(line);
            // asm_string_view_print(temp);
            struct Button button = {.sv = temp, .type = get_button_type(temp)};
            ada_append(struct Button, buttons, button);
        }
    }
    // for (size_t i = 0; i < buttons.length; i++) {
    //     asm_string_view_print(buttons.elements[i].sv);
    // }


    struct {
        size_t capacity;
        size_t length;
        size_t *elements;
    } values = {0};

    ada_append(size_t, values, 0); /* No presses. */
    size_t indexes[3];

    for (size_t i = 0; i < buttons.length; ++i) {
        indexes[0] = i;
        ada_append(size_t, values, get_display_value(buttons, indexes, 1));
        for (size_t j = 0; j < buttons.length; ++j) {
            indexes[1] = j;
            ada_append(size_t, values, get_display_value(buttons, indexes, 2));
            for (size_t k = 0; k < buttons.length; ++k) {
                indexes[2] = k;
                ada_append(size_t, values, get_display_value(buttons, indexes, 3));
            }
        }
    }

    qsort(values.elements, values.length, sizeof(values.elements[0]), compare_size_t);

    size_t sum = 0;
    for (size_t i = 0; i < values.length; ++i) {
        if (i == 0 || values.elements[i] != values.elements[i - 1]) {
            sum += values.elements[i];
        }
    }

    printf("%zu\n", sum);


    ADA_FREE(values.elements);
    ADA_FREE(buttons.elements);


    
    ASM_FREE(sb.elements);

    return 0;
}
