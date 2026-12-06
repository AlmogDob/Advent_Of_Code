#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

struct Barcode_List {
    size_t capacity;
    size_t length;
    struct Asm_String_View *elements;
};

bool does_instructions_tile_the_barcode(struct Asm_String_View instructions, struct Asm_String_View barcode) 
{
    if (instructions.length > barcode.length) {return false;}
    for (size_t i = 0; i < barcode.length; i++) {
        if (barcode.elements[i] == '?') {continue;}
        if (barcode.elements[i] != instructions.elements[i % instructions.length]) {
            return false;
        }
    }

    return true;
}

#define NUMBER_OF_COLORS 6
char colors[NUMBER_OF_COLORS] = {'r', 'o', 'y', 'g', ' b', 'v'};
typedef char Word[100];

bool is_instruction_length_tiles_barcode(struct Asm_String_View barcode, char *instructions, size_t instructions_length, size_t instructions_index)
{
    if (instructions_index >= instructions_length) {
        return false;;
    }
    for (size_t color_index = 0; color_index < NUMBER_OF_COLORS; color_index++) {
        instructions[instructions_index] = colors[color_index];
        // printf("%.*s\n", (int)instructions_index + 1, instructions);
        // printf("%.*s\n", (int)barcode.length, barcode.elements);
        struct Asm_String_View inst = {.elements = instructions, .length = instructions_index + 1};
        // asm_string_view_print(inst);
        if (does_instructions_tile_the_barcode(inst, barcode)) {
            return true;
        }
        if (is_instruction_length_tiles_barcode(barcode, instructions, instructions_length, instructions_index + 1)) {
            return true;
        }
    }

    return false;
}

size_t get_shorts_tiling_instruction_length(struct Asm_String_View barcode)
{
    size_t max_instructions_length = 10;
    for (size_t i = 1; i < max_instructions_length; i++) {
        Word instructions;
        if (is_instruction_length_tiles_barcode(barcode, instructions, i, 0)) {
            return i;
        }
    }

    return 0;
} 

int main()
{
    // struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input1.txt");
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../input.txt");
    struct Asm_String_View sv = asm_string_view_get_from_string_builder(sb);

    struct Barcode_List barcodes = {0};
    ada_init_array(struct Asm_String_View, barcodes);

    for (; sv.length; ) {
        struct Asm_String_View barcode = asm_string_view_chop_by_delimiter(&sv, '\n');
        ada_append(struct Asm_String_View, barcodes, barcode);
    }

    // for (size_t i = 0; i < barcodes.length; i++) {
    //     asm_string_view_print(barcodes.elements[i]);
    // }
    // struct Asm_String_View inst = asm_string_view_from_CLIT("vr");
    // asm_dprintINFO("%d", does_instructions_tile_the_barcode(inst, barcodes.elements[1]));

    size_t count = 0;
    for (size_t i = 0; i < barcodes.length; i++) {
        size_t shorts_tiling_length = get_shorts_tiling_instruction_length(barcodes.elements[i]);
        if (shorts_tiling_length == 0) {
            asm_dprintERROR("increase max_instructions_length");
            return -1;
        }
        count += shorts_tiling_length;
    }

    asm_dprintINFO("%zu", count);

    free(sb.elements);

    return 0;
}
