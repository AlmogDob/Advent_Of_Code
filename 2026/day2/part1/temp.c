#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

struct int_array {
    size_t capacity;
    size_t length;
    int *elements;
};
#define NUMBER_OF_WAYPOINTS 6

int main()
{
    // struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../test_input.txt");
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name("../input.txt");
    struct Asm_String_View sv = asm_string_view_get_from_string_builder(sb);
    struct Asm_String_View program = asm_string_view_chop_by_delimiter(&sv, '\n');
    // program = asm_string_view_chop_by_delimiter(&sv, '\n');
    // program = asm_string_view_chop_by_delimiter(&sv, '\n');
    // program = asm_string_view_chop_by_delimiter(&sv, '\n');


    asm_string_view_print(program);

    char waypoints[NUMBER_OF_WAYPOINTS] = {'r', 'o', 'y', 'g', ' b', 'v'};

    size_t pos = 0;
    size_t dist = 0;

    for (size_t i = 0; i < program.length; i++) {
        char next_waypoint = program.elements[i];
        char current_waypoint = waypoints[pos];   

        if (current_waypoint == next_waypoint) {
            dist += NUMBER_OF_WAYPOINTS;
        }

        while (current_waypoint != next_waypoint) {
            pos++;
            pos %= NUMBER_OF_WAYPOINTS;
            current_waypoint = waypoints[pos];   
            dist++;
        }
    }

    asm_dprintINFO("dist: %zu", dist);

    free(sb.elements);

    return 0;
}
