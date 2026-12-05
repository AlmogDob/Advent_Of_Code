#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

#define NUMBER_OF_WAYPOINTS 6
char waypoints[NUMBER_OF_WAYPOINTS] = {'r', 'o', 'y', 'g', ' b', 'v'};
/*                                      0    1    2    3     4    5  */

size_t instruction_get_index_in_waypoints(char ins)
{
    size_t i = 0;
    for (i = 0; i < NUMBER_OF_WAYPOINTS; i++) {
        if (waypoints[i] == ins) {
            return i;
        }
    }

    asm_dprintERROR("Invalid instruction '%c'. Only 'r', 'o', 'y', 'g', 'b', 'v'", ins);
    exit(-1);
}

size_t instruction_calc_dist(char current_waypoint, char ins)
{
    size_t ins_index = instruction_get_index_in_waypoints(ins);
    size_t current_waypoint_index = instruction_get_index_in_waypoints(current_waypoint);

    if (current_waypoint_index == ins_index) {
        return NUMBER_OF_WAYPOINTS;
    }

    return (ins_index + NUMBER_OF_WAYPOINTS - current_waypoint_index) % NUMBER_OF_WAYPOINTS;
}

size_t find_best_instruction(char current_waypoint, struct Asm_String_View program, size_t current_ins_index) {
    size_t longest_dist = 0;
    size_t longest_dist_index = current_ins_index;
    for (size_t i = current_ins_index; i < program.length; i++) {
        char ins = program.elements[i];
        size_t current_dist =  instruction_calc_dist(current_waypoint, ins);
        if (current_dist > longest_dist) {
            longest_dist = current_dist;
            longest_dist_index = i;
        }
    }

    return longest_dist_index;
}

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


    size_t pos = 0;
    size_t dist = 0;

    for (size_t i = 0; i < program.length; i++) {
        char current_waypoint = waypoints[pos];   
        size_t best_ins_index = find_best_instruction(current_waypoint, program, i);
        // asm_dprintINFO("best ins index %zu", best_ins_index);
        ams_string_view_swap_chars(program, i, best_ins_index);

        char next_waypoint = program.elements[i];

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

    asm_string_view_print(program);
    asm_dprintINFO("dist: %zu", dist);

    free(sb.elements);

    return 0;
}
