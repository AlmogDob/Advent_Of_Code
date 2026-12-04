#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

int main()
{
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input.txt");
    struct Asm_String_View sv = asm_string_view_get_from_string_builder(sb);

    for (; sv.length; ) {
        struct Asm_String_View temp = asm_string_view_chop_by_delimiter(&sv, '\n');
        asm_string_view_print(temp);
    }


    free(sb.elements);

    return 0;
}
