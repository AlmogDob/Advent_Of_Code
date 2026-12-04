#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

struct int_array {
    size_t capacity;
    size_t length;
    int *elements;
};

int main()
{
    // struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input.txt");
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../input.txt");
    struct Asm_String_View sv = asm_string_view_get_from_string_builder(sb);

    struct int_array IDs = {0};
    ada_init_array(int, IDs);
    struct int_array hist = {0};
    ada_init_array(int, hist);

    for (; sv.length; ) {
        struct Asm_String_View temp = asm_string_view_chop_by_delimiter(&sv, '\n');
        ada_append(int, IDs, asm_string_view_to_int(&temp, 10));
    }
    for (size_t i = 0; i < IDs.length; i++) {
        printf("%d\n", IDs.elements[i]);
    }

    size_t biggest_ID = 0;
    for (size_t i = 0; i < IDs.length; i++) {
        if (biggest_ID < IDs.elements[i]) {
            biggest_ID = IDs.elements[i];
        }
    }
    for (size_t i = 0; i < biggest_ID + 1; i++) {
        ada_append(int, hist, 0);
    }
    for (size_t i = 0; i < IDs.length; i++) {
        hist.elements[IDs.elements[i]] += 1;
    }

    for (size_t i = 0; i < hist.length; i++) {
        printf("%zu: %d\n", i, hist.elements[i]);
    }

    size_t ans = 1;
    for (size_t count = 0; count < 3; count++) {
        size_t smallest = biggest_ID;
        size_t smallest_index = 0;
        for (size_t i = 0; i < hist.length; i++) {
            if (hist.elements[i] != 0 && smallest > hist.elements[i]) {
                smallest = hist.elements[i];
                smallest_index = i;
            }
        }
        asm_dprintINFO("smallest ID: %zu", smallest_index);
        ans *= smallest_index;
        hist.elements[smallest_index] = 0;
    }

    asm_dprintINFO("answer: %zu", ans);

    free(sb.elements);
    free(IDs.elements);
    free(hist.elements);

    return 0;
}
