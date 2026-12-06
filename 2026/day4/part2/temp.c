#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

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
#define MAX_WORD_LENGTH 2000
typedef char Word[MAX_WORD_LENGTH];

bool is_instruction_length_tiles_barcode(struct Asm_String_View barcode, size_t length)
{
    ASM_ASSERT(length < MAX_WORD_LENGTH);

    Word instructions;
    for (size_t i = 0; i < length; i++) {
        instructions[i] = '_';
    }
    for (size_t i = 0; i < barcode.length; i++) {
        if (barcode.elements[i] == '?') continue;
        size_t instruction_index = i % length;
        if (instructions[instruction_index] == '_') {
            instructions[instruction_index] = barcode.elements[i];
        } else if (instructions[instruction_index] != barcode.elements[i]) {
            return false;
        }
    }

    printf("%.*s\n", length, instructions);
    return true;
}

size_t get_shorts_tiling_instruction_length(struct Asm_String_View barcode)
{
    size_t max_instructions_length = MAX_WORD_LENGTH;
    for (size_t i = 1; i < max_instructions_length; i++) {
        if (is_instruction_length_tiles_barcode(barcode, i)) {
            return i;
        }
    }

    return 0;
} 

int main()
{
    // struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input1.txt");
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../input.txt");
    struct Asm_String_View sv_file = asm_string_view_get_from_string_builder(sb);

    struct Asm_String_Builder sb_barcode = {0};
    ada_init_array(char, sb_barcode);


    for (; sv_file.length; ) {
        struct Asm_String_View temp = asm_string_view_chop_by_delimiter(&sv_file, '\n');
        for (size_t i = 0; i < temp.length; i++) {
            ada_append(char, sb_barcode, temp.elements[i]);
        }
    }
    struct Asm_String_View barcode = asm_string_view_get_from_string_builder(sb_barcode);
    // asm_string_view_print(barcode);

    // for (size_t i = 0; i < barcodes.length; i++) {
    //     asm_string_view_print(barcodes.elements[i]);
    // }
    // struct Asm_String_View inst = asm_string_view_from_CLIT("vr");
    // asm_dprintINFO("%d", does_instructions_tile_the_barcode(inst, barcodes.elements[1]));

    size_t shorts_tiling_length = get_shorts_tiling_instruction_length(barcode);
    if (shorts_tiling_length == 0) {
        asm_dprintERROR("increase MAX_WORD_LENGTH");
        return -1;
    }

    asm_dprintINFO("%zu", shorts_tiling_length);



    free(sb.elements);
    free(sb_barcode.elements);

    return 0;
}
