#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

enum Location_Type {
    NONE,
    EVALUATED,
    OFFSET,
    BETWEEN
};

struct Location {
    enum Location_Type type;
    struct Asm_String_View name;
    union {
        struct {
            int pos_x;
            int pos_y;
        } evaluated;
        struct {
            struct Asm_String_View reference_name;
            int delta_x;
            int delta_y;
        } offset;
        struct {
            struct Asm_String_View reference_name1;
            struct Asm_String_View reference_name2;
        } between;
    };
};

struct Locations {
    size_t capacity;
    size_t length;
    struct Location *elements;
};

int location_index_get_by_name(struct Locations locations, struct Asm_String_View name)
{
    for (size_t i = 0; i < locations.length; i++) {
        if (0 == asm_string_view_compare(name, locations.elements[i].name)) {
            return (int)i;
        }
    }

    return -1;
}

struct Location evaluate_location(struct Locations locations, size_t loc_index)
{
    struct Location loc = locations.elements[loc_index];
    switch (loc.type){
        case NONE:
        {
            asm_dprintERROR("Problem with given location");
            exit(-1);
        } break;
        case EVALUATED:
        {
            return loc;
        } break;
        case OFFSET:
        {
            int reference_loc_index = location_index_get_by_name(locations, loc.offset.reference_name);
            if (reference_loc_index == -1) {
                asm_dprintERROR("Referenced location in offset is no a location.");
                exit(-1);
            }
            struct Location reference_loc = evaluate_location(locations, reference_loc_index);
            struct Location res_loc = {0};
            res_loc.name = loc.name;
            res_loc.type = EVALUATED;
            res_loc.evaluated.pos_x = loc.offset.delta_x + reference_loc.evaluated.pos_x;
            res_loc.evaluated.pos_y = loc.offset.delta_y + reference_loc.evaluated.pos_y;
            return res_loc;
        } break;
        case BETWEEN:
        {
            int reference_loc1_index = location_index_get_by_name(locations, loc.between.reference_name1);
            if (reference_loc1_index == -1) {
                asm_dprintERROR("Referenced location in offset is no a location.");
                exit(-1);
            }
            struct Location reference_loc1 = evaluate_location(locations, reference_loc1_index);
            int reference_loc2_index = location_index_get_by_name(locations, loc.between.reference_name2);
            if (reference_loc2_index == -1) {
                asm_dprintERROR("Referenced location in offset is no a location.");
                exit(-1);
            }
            struct Location reference_loc2 = evaluate_location(locations, reference_loc2_index);
            struct Location res_loc = {0};
            res_loc.name = loc.name;
            res_loc.type = EVALUATED;
            res_loc.evaluated.pos_x = (reference_loc1.evaluated.pos_x + reference_loc2.evaluated.pos_x) / 2;
            res_loc.evaluated.pos_y = (reference_loc1.evaluated.pos_y + reference_loc2.evaluated.pos_y) / 2;
            return res_loc;
        } break;
    }
}


int main()
{
    const bool sample = false;
    // const bool sample = true;
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name(sample ? "../test_input1.txt" : "../input.txt");
    struct Asm_String_View sv_file = asm_string_view_get_from_string_builder(sb);

    struct Locations locations = {0};
    ada_init_array(struct Location, locations);

    for (; sv_file.length; ) {
        struct Asm_String_View line = asm_string_view_chop_by_delimiter(&sv_file, '\n');
        asm_string_view_print(line);
        struct Location loc = {
            .name = asm_string_view_chop_by_delimiter(&line, ' '),
            .type = NONE,
        };
        asm_string_view_consume(&line, 3);
        if (line.elements[0] == 'a') {
            loc.type = EVALUATED;
            asm_string_view_consume(&line, 3);
            loc.evaluated.pos_x = asm_string_view_to_int(&line, 10);
            asm_string_view_consume(&line, 1);
            loc.evaluated.pos_y = asm_string_view_to_int(&line, 10);
        } else if (line.elements[0] == 'b') {
            loc.type = BETWEEN;
            (void)asm_string_view_chop_by_delimiter(&line, ' ');
            loc.between.reference_name1 = asm_string_view_chop_by_delimiter(&line, ' ');
            (void)asm_string_view_chop_by_delimiter(&line, ' ');
            loc.between.reference_name2 = asm_string_view_chop_by_delimiter(&line, ' ');
        } else {
            loc.type = OFFSET;
            loc.offset.delta_x = asm_string_view_to_int(&line, 10);
            asm_string_view_consume(&line, 1);
            loc.offset.delta_y = asm_string_view_to_int(&line, 10);
            (void)asm_string_view_chop_by_delimiter(&line, ' ');
            (void)asm_string_view_chop_by_delimiter(&line, ' ');
            loc.offset.reference_name = asm_string_view_chop_by_delimiter(&line, ' ');
        }
        ada_append(struct Location, locations, loc);
    }

    int shovel_index = location_index_get_by_name(locations, asm_string_view_from_CLIT("SHOVEL"));
    struct Location shovel = evaluate_location(locations, shovel_index);
    asm_dprintINFO("shovel: {%d,%d}.", shovel.evaluated.pos_x, shovel.evaluated.pos_y);


    ASM_FREE(locations.elements);

    ASM_FREE(sb.elements);

    return 0;
}
