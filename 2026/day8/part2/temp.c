#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

size_t get_password_base_length(size_t step, size_t seed_length) {
    return seed_length + (step * (step + 1)) / 2;
}

size_t get_step_by_password_base_length(size_t seed_length, size_t wanted_minimal_length) {
    if (wanted_minimal_length <= seed_length) return 0;

    /**
     * 0.5 *step^2 + 0.5 * step + seed_length - p = 0
     * step^2 + step + 2(seed_length - p) = 0
     * (step + 1/2)^2 - 1/4 + 2(seed_length - p) = 0
     * (step + 1/2) = +-sqrt(1/4 - 2(seed_length - p))
     * step = -1/2 +-sqrt(1/4 - 2(seed_length - p))
     */

     return (size_t)ceil(-0.5 + sqrt(0.25 - 2 * ((int64_t)seed_length - (int64_t)wanted_minimal_length)));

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

    start += 100000000000000ull;
    for (size_t i = 0; i < length; ++i) {
        size_t p = start - 1 + i;

        while (p >= seed.length) {
            size_t n = get_step_by_password_base_length(seed.length, p + 1);
            size_t before = get_password_base_length(n - 1, seed.length);
            size_t offset = p - before;
            p = 2 * n - 2 - offset;
        }

        putchar(seed.elements[p]);
    }
putchar('\n');




    ASM_FREE(sb.elements);

    return 0;
}
