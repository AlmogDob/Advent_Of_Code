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

    struct Display temp_disp = {0};
    ada_init_array(char, temp_disp.sb);
    
    asm_string_builder_append_string_view(&temp_disp.sb, asm_string_view_get_from_string_builder(disp->sb));
    temp_disp.value = disp->value;

    switch (button.type)
    {
        case APPEND:
        {
            if (temp_disp.value == 0) {
                temp_disp.sb.length = 0;
            }
            asm_string_builder_append_string_view(&temp_disp.sb, button.sv);
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(temp_disp.sb);
            temp_disp.value = asm_string_view_to_size_t(&temp, 10);
        } break;
        case MULTIPLY:
        {
            asm_string_view_chop_by_delimiter(&button.sv, '*');
            size_t multiplier = asm_string_view_to_size_t(&button.sv, 10);
            temp_disp.value *= multiplier;
            ASM_FREE(temp_disp.sb.elements);
            temp_disp.sb = asm_size_t_to_string_builder(temp_disp.value, 10);
        } break;
        case DIVIDE:
        {
            asm_string_view_chop_by_delimiter(&button.sv, '/');
            size_t divider = asm_string_view_to_size_t(&button.sv, 10);
            temp_disp.value /= divider;
            ASM_FREE(temp_disp.sb.elements);
            temp_disp.sb = asm_size_t_to_string_builder(temp_disp.value, 10);
        } break;
        case REPLACE:
        {
            struct Asm_String_View A_value = asm_string_view_chop_by_delimiter(&button.sv, '-');
            asm_string_view_consume(&button.sv, 1);
            struct Asm_String_View B_value = button.sv;
            asm_string_builder_replace_str1_with_str2(&temp_disp.sb, A_value.elements, A_value.length, B_value.elements, B_value.length);
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(temp_disp.sb);
            temp_disp.value = asm_string_view_to_size_t(&temp, 10);
        } break;
        case OCT:
        {
            ASM_FREE(temp_disp.sb.elements);
            temp_disp.sb = asm_size_t_to_string_builder(temp_disp.value, 8);
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(temp_disp.sb);
            temp_disp.value = asm_string_view_to_size_t(&temp, 10);
        } break;
        case BKSP:
        {
            if (temp_disp.sb.length == 1) {
                temp_disp.sb.elements[0] = '0';
            } else {
                temp_disp.sb.length--;
            }
            struct Asm_String_View temp = asm_string_view_get_from_string_builder(temp_disp.sb);
            temp_disp.value = asm_string_view_to_size_t(&temp, 10);
        } break;
    }

    if (temp_disp.sb.length > 4) {
        ASM_FREE(temp_disp.sb.elements);
    } else {
        ASM_FREE(disp->sb.elements);
        *disp = temp_disp;
    }
}

enum { VALUE_COUNT = 10000, DISPLAY_COUNT = 11110 };

struct Search {
    bool seen_display[DISPLAY_COUNT];
    bool counted_value[VALUE_COUNT];
    struct Display pending[DISPLAY_COUNT];
    size_t pending_count;
    size_t sum;
};

// Takes ownership of disp.sb.elements, even if the display is a duplicate.
static void push_display(struct Search *search, struct Display disp)
{
    static const size_t offsets[] = {0, 0, 10, 110, 1110};
    size_t key = offsets[disp.sb.length] + disp.value;

    if (search->seen_display[key]) {
        ASM_FREE(disp.sb.elements);
        return;
    }

    search->seen_display[key] = true;
    search->pending[search->pending_count++] = disp;

    if (!search->counted_value[disp.value]) {
        search->counted_value[disp.value] = true;
        search->sum += disp.value;
    }
}

static void search_displays(struct Buttons buttons, struct Search *search)
{
    struct Display start = {0};
    ada_append(char, start.sb, '0');
    push_display(search, start);

    while (search->pending_count != 0) {
        struct Display current = search->pending[--search->pending_count];
        size_t i = 0;

        while (i < buttons.length) {
            struct Display next = {.value = current.value};
            asm_string_builder_append_string_view(
                &next.sb, asm_string_view_get_from_string_builder(current.sb));

            update_display(&next, buttons.elements[i]);
            push_display(search, next);
            ++i;
        }

        ASM_FREE(current.sb.elements);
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
    /* BY AI */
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


    static struct Search search;
    search_displays(buttons, &search);
    printf("%zu\n", search.sum);

    ADA_FREE(buttons.elements);


    
    ASM_FREE(sb.elements);

    return 0;
}
