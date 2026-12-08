#define ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#include "Almog_String_Manipulation.h"

#include "Almog_Dynamic_Array.h"

#define MAX_CONNECTED_LIGHTS 4

struct Light {
    size_t ID;
    int connected_IDs[MAX_CONNECTED_LIGHTS];
    size_t connected_IDs_count;
};

struct Lights {
    size_t capacity;
    size_t length;
    struct Light *elements;
};

void light_print(struct Light light)
{
    printf("ID: %zu | {", light.ID);
    for (size_t i = 0; i < MAX_CONNECTED_LIGHTS; i++) {
        printf("%s%d", i == 0 ? "" : ", ", light.connected_IDs[i]);
    }
    printf("}\n");
}

bool light1_is_in_light2(struct Light light1, struct Light light2)
{
    for (size_t i = 0; i < light2.connected_IDs_count; i++) {
        if (light2.connected_IDs[i] == light1.ID) {
            return true;
        }
    }
    return false;
}

int light_index_get_by_ID(struct Lights lights, size_t ID)
{
    for (size_t i = 0; i < lights.length; i++) {
        if (lights.elements[i].ID == ID) {
            return (int)i;
        }
    }

    return -1;
}

void connect_all_connected_IDs(struct Lights *lights, size_t light_index)
{
    ASM_ASSERT(light_index < lights->length);

    struct Light current_light = lights->elements[light_index];
    size_t light_ID = current_light.ID;
    for (size_t i = 0; i < current_light.connected_IDs_count; i++) {
        size_t ID_to_check = (size_t)current_light.connected_IDs[i];
        int light_to_check_index = light_index_get_by_ID(*lights, ID_to_check);
        // asm_dprintINFO("%zu", ID_to_check);
        if (light_to_check_index == -1) {
            struct Light light_to_add = {
                .ID = ID_to_check,
                .connected_IDs = {(int)light_ID, -1, -1, -1},
                .connected_IDs_count = 1,
            };
            ada_append(struct Light, *lights, light_to_add);
            continue;
        }
        struct Light *light_to_check = &lights->elements[light_to_check_index];
        if (!light1_is_in_light2(current_light, *light_to_check)) {
            light_to_check->connected_IDs[light_to_check->connected_IDs_count++] = (int)light_ID;
        }
    }
}

void lights_print(struct Lights lights)
{
    printf("------------------------------\n");
    for (size_t i = 0; i < lights.length; i++) {
        light_print(lights.elements[i]);
    }
    printf("------------------------------\n");
}

void perform_bfs(struct Lights lights, size_t *results, size_t start_index)
{
    ASM_ASSERT(start_index < lights.length);

    size_t *queue = ASM_MALLOC(lights.length * sizeof(*queue));
    if (queue == NULL) {
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < lights.length; i++) {
        results[i] = SIZE_MAX;
    }

    size_t head = 0;
    size_t tail = 0;
    results[start_index] = 0;
    queue[tail++] = start_index;

    while (head < tail) {
        size_t current = queue[head++];
        const struct Light *light = &lights.elements[current];

        for (size_t i = 0; i < light->connected_IDs_count; i++) {
            int index = light_index_get_by_ID( lights, (size_t)light->connected_IDs[i]);
            ASM_ASSERT(index >= 0);

            size_t next = (size_t)index;
            if (results[next] == SIZE_MAX) {
                results[next] = results[current] + 1;
                queue[tail++] = next;
            }
        }
    }

    ASM_FREE(queue);
}

int main()
{
    const bool sample = false;
    struct Asm_String_Builder sb = asm_string_builder_get_from_file_name(sample ? "../test_input1.txt" : "../input.txt");
    struct Asm_String_View sv_file = asm_string_view_get_from_string_builder(sb);

    struct Lights lights = {0};
    ada_init_array(struct Light, lights);

    for (; sv_file.length; ) {
        struct Asm_String_View line = asm_string_view_chop_by_delimiter(&sv_file, '\n');
        struct Light light = {.ID = asm_string_view_to_size_t(&line, 10), {-1, -1, -1, -1}, .connected_IDs_count = 0};
        for (; line.length; ) {
            asm_string_view_consume(&line, 1);
            light.connected_IDs[light.connected_IDs_count++] = asm_string_view_to_int(&line, 10); 
        }
        ada_append(struct Light, lights, light);
    }

    // lights_print(lights);
    for (size_t i = 0; i < lights.length; i++) {
        connect_all_connected_IDs(&lights, i);
    }
    lights_print(lights);

    asm_dprintINFO("lights length: %zu, sqrt: %f", lights.length, sqrt((double)lights.length));

    size_t indexes_of_corners[4];
    size_t corners_count = 0;
    for (size_t i = 0; i < lights.length; i++) {
        struct Light current_light = lights.elements[i];
        if (current_light.connected_IDs_count == 2) {
            if (corners_count == 4) {
                asm_dprintERROR("Found more than four corners");
                exit(EXIT_FAILURE);
            }
            indexes_of_corners[corners_count++] = i;
        }
    }
    if (corners_count != 4) {
        asm_dprintERROR("Expected four corners, found %zu", corners_count);
        exit(EXIT_FAILURE);
    }

    size_t *bfs_results[4];
    for (size_t i = 0; i < 4; ++i) {
        bfs_results[i] = ASM_MALLOC(lights.length * sizeof(*bfs_results[i]));
        if (bfs_results[i] == NULL) {
            asm_dprintERROR("Could not allocate BFS results");
            exit(EXIT_FAILURE);
        }
        perform_bfs(lights, bfs_results[i], indexes_of_corners[i]);
    }

    /* BY AI, The idea is mine, but I don't have power for linear algebra */
    size_t opposite = 1;
    for (size_t k = 2; k < 4; ++k) {
        if (bfs_results[0][indexes_of_corners[k]] >
            bfs_results[0][indexes_of_corners[opposite]]) {
            opposite = k;
        }
    }
    size_t a = opposite == 1 ? 2 : 1;
    size_t b = opposite == 3 ? 2 : 3;
    int64_t L = (int64_t)bfs_results[0][indexes_of_corners[a]];

    const size_t ids[4] = {1, 2, 3, sample ? 7 : 2026};
    struct Point {
        int64_t x, y;
    };
    const struct Point real[3] = {
        {sample ? 11 : 47, sample ? 20 : 30},
        {sample ? 10 : 29, sample ? 22 : 59},
        {sample ? 12 : 56, sample ? 20 : 35},
    };
    struct Point local[4];
    for (size_t i = 0; i < 4; ++i) {
        int index = light_index_get_by_ID(lights, ids[i]);
        if (index < 0) {
            asm_dprintERROR("Light %zu not found", ids[i]);
            exit(EXIT_FAILURE);
        }
        int64_t d0 = (int64_t)bfs_results[0][index];
        int64_t da = (int64_t)bfs_results[a][index];
        int64_t db = (int64_t)bfs_results[b][index];
        local[i] = (struct Point){
            .x = (L + d0 - da) / 2,
            .y = (L + d0 - db) / 2,
        };
    }

    bool found = false;
    for (unsigned mask = 0; mask < 8; ++mask) {
        bool swap = (mask & 1u) != 0;
        int sx = (mask & 2u) ? -1 : 1;
        int sy = (mask & 4u) ? -1 : 1;

        struct Point mapped[4];
        for (size_t i = 1; i < 4; ++i) {
            int64_t dx = local[i].x - local[0].x;
            int64_t dy = local[i].y - local[0].y;
            mapped[i] = (struct Point){
                .x = real[0].x + sx * (swap ? dy : dx),
                .y = real[0].y + sy * (swap ? dx : dy),
            };
        }

        if (mapped[1].x != real[1].x || mapped[1].y != real[1].y ||
            mapped[2].x != real[2].x || mapped[2].y != real[2].y) {
            continue;
        }
        printf("%jd,%jd\n", (intmax_t)mapped[3].x, (intmax_t)mapped[3].y);
        found = true;
        break;
    }

    for (size_t i = 0; i < 4; ++i) {
        ASM_FREE(bfs_results[i]);
    }
    if (!found) {
        asm_dprintERROR("No orientation matches lights 1, 2, and 3");
        exit(EXIT_FAILURE);
    }


    ASM_FREE(lights.elements);
    ASM_FREE(sb.elements);

    return 0;
}
