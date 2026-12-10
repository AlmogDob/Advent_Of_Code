#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"
#include "Almog_Dynamic_Array.h"

#define ALMOG_MATRIX_LIBRARY_IMPLEMENTATION
#define ALMOG_LINEAR_ALGEBRA_IMPLEMENTATION
#include "Almog_Linear_Algebra.h"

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

int location_index_where_name_is_reference_offset_get(struct Locations locations, struct Asm_String_View name)
{
    for (size_t i = 0; i < locations.length; i++) {
        struct Location loc = locations.elements[i];
        if (loc.type == OFFSET) {
            if (0 == asm_string_view_compare(name, loc.offset.reference_name)) {
                return (int)i;
            }
        }
    }

    return -1;
}

int location_index_where_name_is_reference_between_get(struct Locations locations, struct Asm_String_View name)
{
    for (size_t i = 0; i < locations.length; i++) {
        struct Location loc = locations.elements[i];
        if (loc.type == BETWEEN) {
            if (0 == asm_string_view_compare(name, loc.between.reference_name1) || 0 == asm_string_view_compare(name, loc.between.reference_name2)) {
                return (int)i;
            }
        }
    }

    return -1;
}

void location_print(struct Location loc)
{
    printf("name: %.*s\n", (int)loc.name.length, loc.name.elements);
    switch (loc.type){
        case NONE:
        {
            printf("NONE\n");
        } break;
        case EVALUATED:
        {
            printf("{%d,%d}\n", loc.evaluated.pos_x, loc.evaluated.pos_y);
        } break;
        case OFFSET:
        {
            printf("{%d,%d} from %.*s\n", loc.offset.delta_x, loc.offset.delta_y, (int)loc.offset.reference_name.length, loc.offset.reference_name.elements);
        } break;
        case BETWEEN:
        {
            printf("%.*s and %.*s\n", (int)loc.between.reference_name1.length, loc.between.reference_name1.elements, (int)loc.between.reference_name2.length, loc.between.reference_name2.elements);
        } break;
    }
}

struct Asm_SV_Array get_all_locations_name(struct Locations locations)
{
    struct Asm_SV_Array location_names = {0};
    ada_init_array(struct Asm_String_View, location_names);
    for (size_t i = 0; i < locations.length; i++) {
        struct Location current_loc = locations.elements[i];
        if (-1 == asm_string_view_in_sv_array(location_names, current_loc.name)) {
            ada_append(struct Asm_String_View, location_names, current_loc.name);
        }
        if (current_loc.type == OFFSET) {
            if (-1 == asm_string_view_in_sv_array(location_names, current_loc.offset.reference_name)) {
                ada_append(struct Asm_String_View, location_names, current_loc.offset.reference_name);
            }
        } else if (current_loc.type == BETWEEN) {
            if (-1 == asm_string_view_in_sv_array(location_names, current_loc.between.reference_name1)) {
                ada_append(struct Asm_String_View, location_names, current_loc.between.reference_name1);
            }
            if (-1 == asm_string_view_in_sv_array(location_names, current_loc.between.reference_name2)) {
                ada_append(struct Asm_String_View, location_names, current_loc.between.reference_name2);
            }
        }
    }

    return location_names;
}

void find_name(struct Locations locations, struct Asm_String_View name, int *x, int *y)
{
    struct Asm_SV_Array location_names = get_all_locations_name(locations);
    asm_dprintSIZE_T(location_names.length);
    struct Aml_Mat2d A = aml_mat2d_alloc(locations.length, location_names.length + 2);
    aml_fill(A, 0);

    for (size_t i = 0; i < locations.length; i++) {
        struct Location current_loc = locations.elements[i];
        switch (current_loc.type) {
            case NONE:
            {
                asm_dprintERROR("Got NONE location type.");
                exit(-1);
            } break;
            case EVALUATED:
            {
                int index = asm_string_view_in_sv_array(location_names, current_loc.name);
                if (index == -1) {
                    asm_dprintERROR("Got location name that is not in location names array.");
                    exit(-1);
                }
                AML_MAT2D_AT(A, i, (size_t)index) += 1;
                AML_MAT2D_AT(A, i, A.cols-2) += current_loc.evaluated.pos_x;
                AML_MAT2D_AT(A, i, A.cols-1) += current_loc.evaluated.pos_y;
            } break;
            case OFFSET:
            {
                int current_index = asm_string_view_in_sv_array(location_names, current_loc.name);
                if (current_index == -1) {
                    asm_dprintERROR("Got location name that is not in location names array.");
                    exit(-1);
                }
                int ref_index = asm_string_view_in_sv_array(location_names, current_loc.offset.reference_name);
                if (ref_index == -1) {
                    asm_dprintERROR("Got location name that is not in location names array.");
                    exit(-1);
                }
                AML_MAT2D_AT(A, i, (size_t)current_index) += 1;
                AML_MAT2D_AT(A, i, (size_t)ref_index) += -1;
                AML_MAT2D_AT(A, i, A.cols-2) += current_loc.offset.delta_x;
                AML_MAT2D_AT(A, i, A.cols-1) += current_loc.offset.delta_y;
            } break;
            case BETWEEN:
            {
                int current_index = asm_string_view_in_sv_array(location_names, current_loc.name);
                if (current_index == -1) {
                    asm_dprintERROR("Got location name that is not in location names array.");
                    exit(-1);
                }
                int ref1_index = asm_string_view_in_sv_array(location_names, current_loc.between.reference_name1);
                if (ref1_index == -1) {
                    asm_dprintERROR("Got location name that is not in location names array.");
                    exit(-1);
                }
                int ref2_index = asm_string_view_in_sv_array(location_names, current_loc.between.reference_name2);
                if (ref2_index == -1) {
                    asm_dprintERROR("Got location name that is not in location names array.");
                    exit(-1);
                }
                AML_MAT2D_AT(A, i, (size_t)current_index) += 2;
                AML_MAT2D_AT(A, i, (size_t)ref1_index) += -1;
                AML_MAT2D_AT(A, i, (size_t)ref2_index) += -1;
                AML_MAT2D_AT(A, i, A.cols-2) += 0;
                AML_MAT2D_AT(A, i, A.cols-1) += 0;
            } break;
        }
    }

    ala_reduce(A, ALA_REDUCE_RAW_SWAP, NULL);

    // AML_PRINT(A);

    int wanted_col = asm_string_view_in_sv_array(location_names, name);
    size_t new_raw = 0;
    for (; wanted_col >= 0 && new_raw < A.rows; ++new_raw) {
        size_t pivot_col;
        if (aml_row_find_first_non_zero_value(A, new_raw, &pivot_col) && pivot_col == (size_t)wanted_col) {
            break;
        }
    }
    if (wanted_col < 0 || new_raw == A.rows) {
        asm_dprintERROR("No pivot found for X.");
        exit(EXIT_FAILURE);
    }    
    if (x) *x = (int)AML_MAT2D_AT(A, new_raw, A.cols-2);
    if (y) *y = (int)AML_MAT2D_AT(A, new_raw, A.cols-1);


    aml_mat2d_free(A);
    ASM_FREE(location_names.elements);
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
        // asm_string_view_print(line);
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

    int x = 0, y = 0;
    // struct Asm_String_View sv = asm_string_view_from_CLIT("SHOVEL");
    struct Asm_String_View sv = asm_string_view_from_CLIT("X");
    find_name(locations, sv, &x, &y);
    asm_dprintINFO("%.*s: {%d,%d}", (int)sv.length, sv.elements, x, y);

    ASM_FREE(locations.elements);

    ASM_FREE(sb.elements);

    return 0;
}
