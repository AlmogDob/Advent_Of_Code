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

bool is_part_of_square_with_length_a(size_t a, size_t r, size_t c, struct Map map)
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
    // for (size_t r = 0; r < map.rows; r++) {
    //     for (size_t c = 0; c < map.cols; c++) {
    //         printf("%c, ", MAT_AT(map, r, c));
    //     }
    //     printf("\n");
    // }

    size_t count = 0;
    for (size_t r = 0; r < map.rows; r++) {
        for (size_t c = 0; c < map.cols; c++) {
            size_t max_a = min(map.cols - c - 1, map.rows - r - 1);
            for (size_t a = 1; a <= max_a; a++) {
                count += is_part_of_square_with_length_a(a, r, c, map);
            }
        }
    }

    asm_dprintINFO("num of squares: %zu", count);



    free(sb.elements);

    return 0;
}
