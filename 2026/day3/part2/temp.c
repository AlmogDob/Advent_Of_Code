#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

struct Map {
    size_t capacity;
    size_t length;
    size_t rows;
    size_t cols;
    size_t stride_r; 
    char *elements;
};
#if defined(_WIN32) || defined(_WIN64) 
    #pragma warning(disable : 4709)
#endif
#define MAT_AT(m, i, j) (m).elements[(ASM_ASSERT((i) < (m).rows && (j) < (m).cols), (i) * (m).stride_r + (j))]

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

bool is_part_of_aa_square_with_length_a(size_t a, size_t r, size_t c, struct Map map)
{
    if (a < 1) {return false;}
    if (MAT_AT(map, r, c) != '#') {return false;}
    if (a >= map.rows - r + 1) {return false;}
    if (a >= map.cols - c + 1) {return false;}
    if (MAT_AT(map, r+a, c) != '#') {return false;}
    if (MAT_AT(map, r, c+a) != '#') {return false;}
    if (MAT_AT(map, r+a, c+a) != '#') {return false;}
    return true;
}

size_t number_of_part_of_square(size_t r, size_t c, struct Map map)
{
    if (MAT_AT(map, r, c) != '#') {
        return 0;
    }

    size_t count = 0;
    const size_t down = map.rows - 1 - r;
    const size_t right = map.cols - 1 - c;
    const size_t max_dr = min(c, down);

    for (size_t dr = 0; dr <= max_dr; dr++) {
        const size_t max_dc = min(right, down - dr);

        for (size_t dc = 1; dc <= max_dc; dc++) {
            if (MAT_AT(map, r + dr, c + dc) == '#' &&
                MAT_AT(map, r + dc, c - dr) == '#' &&
                MAT_AT(map, r + dr + dc, c - dr + dc) == '#') {
                count++;
            }
        }
    }

    return count;
}


int main()
{
    // struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input5.txt");
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../input.txt");
    struct Asm_String_View sv = asm_string_view_get_from_string_builder(sb);

    struct Map map = {0};
    ada_init_array(char, map);

    for (; sv.length; ) {
        struct Asm_String_View temp = asm_string_view_chop_by_delimiter(&sv, '\n');
        asm_string_view_print(temp);
        map.cols = 0;
        for (size_t i = 0; i < temp.length; i++) {
            ada_append(char, map, temp.elements[i]);
            map.cols++;
        }
        map.rows++;
    }
    map.stride_r = map.cols;

    asm_dprintINFO("(%zu x %zu)\n", map.rows, map.cols);
    for (size_t r = 0; r < map.rows; r++) {
        for (size_t c = 0; c < map.cols; c++) {
            printf("%c, ", MAT_AT(map, r, c));
        }
        printf("\n");
    }

    size_t count = 0;
    for (size_t r = 0; r < map.rows; r++) {
        for (size_t c = 0; c < map.cols; c++) {
            count += number_of_part_of_square(r, c, map);
        }
    }

    asm_dprintINFO("num of squares: %zu", count);



    free(sb.elements);

    return 0;
}
