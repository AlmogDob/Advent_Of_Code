#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

void perform_step(struct Asm_String_Builder *sb, size_t step) {
    for (size_t i = step; i > 0; i--) {
        asm_ada_append(char, *sb, sb->elements[(step-1) + i - 1]);
    }
}

int main()
{
    bool sample = false;
    // sample = true;
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name(sample ? "../test_input1.txt" : "../input.txt");
    struct Asm_String_View sv_file = asm_string_view_get_from_string_builder(sb);

    struct Asm_String_View seed = {0};
    size_t start = 0, length = 0;

    for (; sv_file.length; ) {
        struct Asm_String_View line = asm_string_view_chop_by_delimiter(&sv_file, '\n');
        asm_string_view_print(line);
        if (line.elements[0] == 'S') {
            asm_string_view_chop_by_delimiter(&line, ':');
            asm_string_view_consume(&line, 1);
            seed = line;
        } else {
            asm_string_view_chop_by_delimiter(&line, ' ');
            if (line.elements[0] == 's') {
                asm_string_view_chop_by_delimiter(&line, ':');
                asm_string_view_consume(&line, 1);
                start = asm_string_view_to_size_t(&line, 10);
            } else {
                asm_string_view_chop_by_delimiter(&line, ':');
                asm_string_view_consume(&line, 1);
                length = asm_string_view_to_size_t(&line, 10);
            }
        }
    }
    asm_dprintINFO("seed: \"%.*s\" | start: %zu | length: %zu", (int)seed.length, seed.elements, start, length);

    struct Asm_String_Builder password_base = asm_string_builder_get_from_string_view(seed);
    // asm_string_builder_print(password_base);
    for (size_t i = 1; password_base.length < start + length; i++) {
        // printf("%zu\n", i);
        perform_step(&password_base, i);
    }
    // asm_string_builder_print(password_base);
    asm_dprintINFO("password: \"%.*s\"", (int)length, &password_base.elements[start-1]);


    ASM_FREE(password_base.elements);
    ASM_FREE(sb.elements);

    return 0;
}
