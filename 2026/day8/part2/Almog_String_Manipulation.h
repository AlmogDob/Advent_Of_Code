#ifndef ALMOG_STRING_MANIPULATION_H_
#define ALMOG_STRING_MANIPULATION_H_

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <float.h>
#include <stdint.h>
#include <limits.h>
#include <math.h>

#ifndef ASM_MALLOC
    #include <stdlib.h>
    #define ASM_MALLOC malloc
#endif

#ifndef ASM_REALLOC
    #include <stdlib.h>
    #define ASM_REALLOC realloc
#endif

#ifndef ASM_FREE
    #include <stdlib.h>
    #define ASM_FREE free
#endif

#ifndef ASM_EXIT
    #include <stdlib.h>
    #define ASM_EXIT exit
    #define ASM_EXIT_FAILURE EXIT_FAILURE
    #define ASM_EXIT_SUCCESS EXIT_SUCCESS
#endif

#ifndef ASM_ASSERT
    #include <assert.h>
    #define ASM_ASSERT assert
#endif

struct Asm_String_Builder {
    size_t capacity;
    size_t length;
    char *elements;
};

struct Asm_String_View {
    size_t length;
    char *elements;
};

struct Asm_SV_Array {
    size_t capacity;
    size_t length;
    struct Asm_String_View *elements;
};

#define asm_dprintINFO(...)                                         \
    do {                                                            \
        fprintf(stdout, "[INFO] %s:%d:\n%*sIn function '%s':\n%*s", \
                __FILE__, __LINE__, 7, "", __func__, 7, "");        \
        fprintf(stdout, __VA_ARGS__);                               \
        fputc('\n', stdout);                                        \
    } while (0)
#define asm_dprintWARNING(...)                                          \
    do {                                                                \
        fprintf(stderr, "[WARNING] %s:%d:\n%*sIn function '%s':\n%*s",  \
                __FILE__, __LINE__, 10, "", __func__, 10, "");          \
        fprintf(stderr, __VA_ARGS__);                                   \
        fputc('\n', stderr);                                            \
    } while (0)
#define asm_dprintERROR(...)                                        \
    do {                                                            \
        fprintf(stderr, "[Error] %s:%d:\n%*sIn function '%s':\n%*s",\
                __FILE__, __LINE__, 8, "", __func__, 8, "");        \
        fprintf(stderr, __VA_ARGS__);                               \
        fputc('\n', stderr);                                        \
    } while (0)
#define asm_dprintSIZE_T(var) asm_dprintINFO(#var" = %zu", var)
#define asm_dprintINT(var) asm_dprintINFO(#var" = %d", var)
#define asm_dprintFLOAT(var) asm_dprintINFO(#var" = %g", var)
#define asm_dprintDOUBLE(var) asm_dprintFLOAT(var)
#define asm_dprintSTRING(var) asm_dprintINFO(#var" = %s", var)

#define asm_string_view_from_CLIT(lit) ((struct Asm_String_View){.length = sizeof(lit) - 1, .elements = (lit)})
#define asm_min(a, b) ((a) < (b) ? (a) : (b))
#define asm_max(a, b) ((a) > (b) ? (a) : (b))

#ifndef ASM_DEF
    #ifdef ASM_DEF_STATIC
        #define ASM_DEF static
    #else
        #define ASM_DEF extern
    #endif
#endif


ASM_DEF struct Asm_String_Builder   asm_double_to_string_builder(double value);
ASM_DEF struct Asm_String_Builder   asm_float_to_string_builder(float value);
ASM_DEF struct Asm_String_Builder   asm_int_to_string_builder(int value, size_t base);
ASM_DEF struct Asm_String_Builder   asm_size_t_to_string_builder(size_t value, size_t base);

ASM_DEF void                        asm_string_builder_append_string_view(struct Asm_String_Builder *sb, struct Asm_String_View sv);
ASM_DEF void                        asm_string_builder_insert_str(struct Asm_String_Builder *sb, size_t index, char *str, size_t str_length);
ASM_DEF void                        asm_string_builder_replace_char1_with_char2(struct Asm_String_Builder sb, char char1, char char2);
ASM_DEF void                        asm_string_builder_replace_str1_with_str2(struct Asm_String_Builder *sb, char *str1, size_t str1_length, char *str2, size_t str2_length);
ASM_DEF struct Asm_String_Builder   asm_string_builder_get_from_file_name(char *file_name);
ASM_DEF struct Asm_String_Builder   asm_string_builder_get_from_string_view(struct Asm_String_View sv);
                                    #define asm_string_builder_print(sb) do {asm_dprintINFO("%s:", #sb); asm_string_view_print_imp(asm_string_view_get_from_string_builder((sb)), 11);} while (0)

ASM_DEF struct Asm_String_View      asm_string_view_chop_by_delimiter(struct Asm_String_View *sv, char delimiter);
ASM_DEF int                         asm_string_view_compare(struct Asm_String_View sv1, struct Asm_String_View sv2);
                                    #define asm_string_view_compare_CLIT(sv, lit) asm_string_view_compare(sv, asm_string_view_from_CLIT(lit))
ASM_DEF void                        asm_string_view_consume(struct Asm_String_View *sv, size_t n);
ASM_DEF int                         asm_string_view_digit(char ch);
ASM_DEF struct Asm_String_View      asm_string_view_get_from_string_builder(struct Asm_String_Builder sb);
ASM_DEF int                         asm_string_view_in_sv_array(struct Asm_SV_Array sv_array, struct Asm_String_View sv);
                                    #define asm_string_view_print(sv) do {asm_dprintINFO("%s:", #sv); asm_string_view_print_imp((sv), 11);} while (0)
ASM_DEF void                        asm_string_view_print_imp(struct Asm_String_View sv, size_t padding);
ASM_DEF size_t                      asm_string_view_skip_space(struct Asm_String_View sv);

ASM_DEF double                      asm_string_view_to_double(struct Asm_String_View *sv, size_t base);
ASM_DEF float                       asm_string_view_to_float(struct Asm_String_View *sv, size_t base);
ASM_DEF int                         asm_string_view_to_int(struct Asm_String_View *sv, size_t base);
ASM_DEF size_t                      asm_string_view_to_size_t(struct Asm_String_View *sv, size_t base);

#endif /*ALMOG_STRING_MANIPULATION_H_*/

#ifdef ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#undef ALMOG_STRING_MANIPULATION_IMPLEMENTATION

#ifndef ASM_ADA_INIT_CAPACITY
    #define ASM_ADA_INIT_CAPACITY 5
#endif

#ifndef ASM_ADA_MALLOC
    #define ASM_ADA_MALLOC ASM_MALLOC
#endif

#ifndef ASM_ADA_REALLOC
    #define ASM_ADA_REALLOC ASM_REALLOC
#endif

#ifndef ASM_ADA_FREE
    #define ASM_ADA_FREE ASM_FREE
#endif

#ifndef ASM_ADA_EXIT
    #define ASM_ADA_EXIT ASM_EXIT
    #define ASM_ADA_EXIT_FAILURE ASM_EXIT_FAILURE
    #define ASM_ADA_EXIT_SUCCESS ASM_EXIT_SUCCESS
#endif

#ifndef ASM_ADA_ASSERT
    #define ASM_ADA_ASSERT ASM_ASSERT
#endif

#define asm_ada_dprintINFO(...)                                         \
    do {                                                            \
        fprintf(stdout, "[INFO] %s:%d:\n%*sIn function '%s':\n%*s", \
                __FILE__, __LINE__, 7, "", __func__, 7, "");        \
        fprintf(stdout, __VA_ARGS__);                               \
        fputc('\n', stdout);                                        \
    } while (0)
#define asm_ada_dprintWARNING(...)                                          \
    do {                                                                \
        fprintf(stderr, "[WARNING] %s:%d:\n%*sIn function '%s':\n%*s",  \
                __FILE__, __LINE__, 10, "", __func__, 10, "");          \
        fprintf(stderr, __VA_ARGS__);                                   \
        fputc('\n', stderr);                                            \
    } while (0)
#define asm_ada_dprintERROR(...)                                        \
    do {                                                            \
        fprintf(stderr, "[Error] %s:%d:\n%*sIn function '%s':\n%*s",\
                __FILE__, __LINE__, 8, "", __func__, 8, "");        \
        fprintf(stderr, __VA_ARGS__);                               \
        fputc('\n', stderr);                                        \
    } while (0)

static inline void asm_ada_internal_fail(const char *message) {
    asm_ada_dprintERROR("%s", message); 
    ASM_ADA_EXIT(ASM_ADA_EXIT_FAILURE);
}

static inline void *asm_ada_internal_allocate(size_t capacity, size_t element_size) {
    if (capacity > SIZE_MAX / element_size) {
        asm_ada_internal_fail("Dynamic array allocation size overflow");
    }
    if (capacity == 0) {
        return NULL;
    }
    void *pointer = ASM_ADA_MALLOC(capacity * element_size);
    if (pointer == NULL) {
        asm_ada_internal_fail("Dynamic array allocation failed");
    }
    return pointer;
}

static inline void *asm_ada_internal_resize(void *pointer, size_t length, size_t capacity, size_t element_size) {
    if (capacity == 0 || capacity < length || capacity > SIZE_MAX / element_size) {
        asm_ada_internal_fail("Invalid dynamic array capacity");
    }
    void *new_pointer = ASM_ADA_REALLOC(pointer, capacity * element_size);
    if (new_pointer == NULL) {
        asm_ada_internal_fail("Dynamic array allocation failed");
    }
    return new_pointer;
}

static inline size_t asm_ada_internal_grown_capacity(size_t capacity, size_t element_size) {
    size_t max_capacity = SIZE_MAX / element_size;
    if (capacity >= max_capacity) {
        asm_ada_internal_fail("Dynamic array capacity overflow");
    }
    size_t increase = capacity / 2 + 1;
    if (increase > max_capacity - capacity) {
        return max_capacity;
    }
    return capacity + increase;
}

#define asm_ada_init_array(type, header)                        \
    do {                                                    \
        size_t asm_ada_internal_capacity = (ASM_ADA_INIT_CAPACITY); \
        ASM_ADA_FREE((header).elements);                        \
        (header).elements = (type *)asm_ada_internal_allocate(  \
            asm_ada_internal_capacity, sizeof(type));           \
        (header).length = 0;                                \
        (header).capacity = asm_ada_internal_capacity;          \
    } while (0)

#define asm_ada_resize(type, header, new_capacity)                          \
    do {                                                                \
        size_t asm_ada_internal_capacity = (new_capacity);                  \
        (header).elements = (type *)asm_ada_internal_resize(                \
            (header).elements, (header).length, asm_ada_internal_capacity,  \
            sizeof(type));                                              \
        (header).capacity = asm_ada_internal_capacity;                      \
    } while (0)

#define asm_ada_append(type, header, value)                                     \
    do {                                                                    \
        type asm_ada_internal_value = (value);                                  \
        if ((header).length == (header).capacity) {                         \
            size_t asm_ada_internal_capacity = asm_ada_internal_grown_capacity(     \
                (header).capacity, sizeof(type));                           \
            (header).elements = (type *)asm_ada_internal_resize(                \
                (header).elements, (header).length, asm_ada_internal_capacity,  \
                sizeof(type));                                              \
            (header).capacity = asm_ada_internal_capacity;                      \
        }                                                                   \
        (header).elements[(header).length] = asm_ada_internal_value;            \
        (header).length++;                                                  \
    } while (0)

#define asm_ada_insert(type, header, value, index)                                  \
    do {                                                                        \
        size_t asm_ada_internal_index = (size_t)(index);                            \
        if (asm_ada_internal_index > (header).length) {                             \
            asm_ada_internal_fail("Dynamic array insertion index out of bounds");   \
        }                                                                       \
        type asm_ada_internal_value = (value);                                      \
        if ((header).length == (header).capacity) {                             \
            size_t asm_ada_internal_capacity = asm_ada_internal_grown_capacity(         \
                (header).capacity, sizeof(type));                               \
            (header).elements = (type *)asm_ada_internal_resize(                    \
                (header).elements, (header).length, asm_ada_internal_capacity,      \
                sizeof(type));                                                  \
            (header).capacity = asm_ada_internal_capacity;                          \
        }                                                                       \
        for (size_t asm_ada_internal_i = (header).length;                           \
            asm_ada_internal_i > asm_ada_internal_index; asm_ada_internal_i--) {            \
            (header).elements[asm_ada_internal_i] =                                 \
                (header).elements[asm_ada_internal_i - 1];                          \
        }                                                                       \
        (header).elements[asm_ada_internal_index] = asm_ada_internal_value;             \
        (header).length++;                                                      \
    } while (0)

#define asm_ada_insert_unordered(type, header, value, index)                        \
    do {                                                                        \
        size_t asm_ada_internal_index = (size_t)(index);                            \
        if (asm_ada_internal_index > (header).length) {                             \
            asm_ada_internal_fail("Dynamic array insertion index out of bounds");   \
        }                                                                       \
        type asm_ada_internal_value = (value);                                      \
        if ((header).length == (header).capacity) {                             \
            size_t asm_ada_internal_capacity = asm_ada_internal_grown_capacity(         \
                (header).capacity, sizeof(type));                               \
            (header).elements = (type *)asm_ada_internal_resize(                    \
                (header).elements, (header).length, asm_ada_internal_capacity,      \
                sizeof(type));                                                  \
            (header).capacity = asm_ada_internal_capacity;                          \
        }                                                                       \
        if (asm_ada_internal_index < (header).length) {                             \
            (header).elements[(header).length] =                                \
                (header).elements[asm_ada_internal_index];                          \
        }                                                                       \
        (header).elements[asm_ada_internal_index] = asm_ada_internal_value;             \
        (header).length++;                                                      \
    } while (0)

#define asm_ada_remove(type, header, index)                                     \
    do {                                                                    \
        size_t asm_ada_internal_index = (size_t)(index);                        \
        if (asm_ada_internal_index >= (header).length) {                        \
            asm_ada_internal_fail("Dynamic array removal index out of bounds"); \
        }                                                                   \
        for (size_t asm_ada_internal_i = asm_ada_internal_index;                    \
            asm_ada_internal_i < (header).length - 1; asm_ada_internal_i++) {       \
            (header).elements[asm_ada_internal_i] =                             \
                (header).elements[asm_ada_internal_i + 1];                      \
        }                                                                   \
        (header).length--;                                                  \
    } while (0)

#define asm_ada_remove_unordered(type, header, index)                           \
    do {                                                                    \
        size_t asm_ada_internal_index = (size_t)(index);                        \
        if (asm_ada_internal_index >= (header).length) {                        \
            asm_ada_internal_fail("Dynamic array removal index out of bounds"); \
        }                                                                   \
        (header).elements[asm_ada_internal_index] =                             \
            (header).elements[(header).length - 1];                         \
        (header).length--;                                                  \
    } while (0)

static struct Asm_String_Builder asm_format_real(double value, int precision)
{
    /* By AI */
    int n = snprintf(NULL, 0, "%.*g", precision, value);
    if (n < 0 || (uintmax_t)n >= SIZE_MAX) {
        return (struct Asm_String_Builder){0};
    }

    size_t length = (size_t)n;
    size_t capacity = length + 1;
    char *elements = ASM_MALLOC(capacity);
    if (elements == NULL) {
        return (struct Asm_String_Builder){0};
    }

    if (snprintf(elements, capacity, "%.*g", precision, value) != n) {
        ASM_FREE(elements);
        return (struct Asm_String_Builder){0};
    }

    return (struct Asm_String_Builder){
        .capacity = capacity,
        .length = length,
        .elements = elements,
    };
}

ASM_DEF struct Asm_String_Builder asm_double_to_string_builder(double value)
{
    /* By AI */
    return asm_format_real(value, DBL_DECIMAL_DIG);
}

ASM_DEF struct Asm_String_Builder asm_float_to_string_builder(float value)
{
    /* By AI */
    return asm_format_real(value, FLT_DECIMAL_DIG);
}

static struct Asm_String_Builder asm_format_integer(uintmax_t magnitude, bool negative, size_t base)
{
    /* By AI */
    if (base < 2 || base > 36) {
        return (struct Asm_String_Builder){0};
    }

    const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    char reversed[sizeof(uintmax_t) * CHAR_BIT];
    size_t count = 0;

    do {
        reversed[count++] = digits[magnitude % base];
        magnitude /= base;
    } while (magnitude != 0);

    size_t length = count + (negative ? 1 : 0);
    char *elements = ASM_MALLOC(length + 1);
    if (elements == NULL) {
        return (struct Asm_String_Builder){0};
    }

    size_t i = 0;
    if (negative) {
        elements[i++] = '-';
    }
    while (count != 0) {
        elements[i++] = reversed[--count];
    }
    elements[i] = '\0';

    return (struct Asm_String_Builder){
        .capacity = length + 1,
        .length = length,
        .elements = elements,
    };
}

ASM_DEF struct Asm_String_Builder asm_int_to_string_builder(int value, size_t base)
{
    /* By AI */
    bool negative = value < 0;
    /* Avoid negating INT_MIN directly. */
    uintmax_t magnitude = negative ? (uintmax_t)(-(value + 1)) + 1 : (uintmax_t)value;

    return asm_format_integer(magnitude, negative, base);
}

ASM_DEF struct Asm_String_Builder asm_size_t_to_string_builder(size_t value, size_t base)
{
    /* By AI */
    return asm_format_integer((uintmax_t)value, false, base);
}

ASM_DEF void asm_string_builder_append_string_view(struct Asm_String_Builder *sb, struct Asm_String_View sv)
{
    ASM_ASSERT(sb);

    for (size_t i = 0; i < sv.length; i++) {
        asm_ada_append(char, *sb, sv.elements[i]);
    }
}

ASM_DEF void asm_string_builder_insert_str(struct Asm_String_Builder *sb, size_t index, char *str, size_t str_length)
{
    for (size_t i = 0; i < str_length; i++) {
        asm_ada_insert(char, *sb, str[i], index + i);
    }
}

ASM_DEF void asm_string_builder_replace_char1_with_char2(struct Asm_String_Builder sb, char char1, char char2)
{
    for (size_t i = 0; i < sb.length; i++) {
        if (sb.elements[i] == char1) {
            sb.elements[i] = char2;
        }
    }
}

ASM_DEF void asm_string_builder_replace_str1_with_str2(struct Asm_String_Builder *sb, char *str1, size_t str1_length, char *str2, size_t str2_length)
{
    ASM_ASSERT(sb);
    if (str1_length == 0) return;

    for (size_t i = 0; str1_length <= sb->length - i;) {
        bool equal = true;
        for (size_t j = 0; j < str1_length; j++) {
            if (sb->elements[i+j] != str1[j]) {
                equal = false;
                break;
            }
        }
        if (equal) {
            for (size_t j = 0; j < str1_length; j++) {
                asm_ada_remove(char, *sb, i);
            }
            asm_string_builder_insert_str(sb, i, str2, str2_length);
            i += str2_length;
        }
        else {
            i++;
        }
    }
}

ASM_DEF struct Asm_String_Builder asm_string_builder_get_from_file_name(char *file_name)
{
    struct Asm_String_Builder res = {0};

    FILE *fp = fopen(file_name, "rt");
    if (fp == NULL) {
        int err = errno;
        asm_dprintERROR("Cannot open file %s: %s", file_name, strerror(err));
        return res;
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        int err = errno;
        asm_dprintERROR("Failed to seek to end of file %s: %s", file_name, strerror(err));
        fclose(fp);
        return res;
    }

    long size = ftell(fp);
    if (size < 0) {
        int err = errno;
        asm_dprintERROR( "Failed to tell size of file %s: %s", file_name, strerror(err));
        fclose(fp);
        return res;
    }

    if (fseek(fp, 0, SEEK_SET) != 0) {
        int err = errno;
        asm_dprintERROR( "Failed to seek to start of file %s: %s", file_name, strerror(err));
        fclose(fp);
        return res;
    }

    res.length = (size_t)size;
    res.capacity = (size_t)size;
    res.elements = ASM_MALLOC(res.length);
    if (res.elements == NULL) {
        asm_dprintERROR("Memory allocation failed for file %s (%zu bytes).", file_name, res.length);
        fclose(fp);
        res.length = 0;
        return res;
    }

    res.length = fread(res.elements, 1, res.capacity, fp);
    if (ferror(fp)) {
        int err = errno;
        asm_dprintERROR("Failed to read file %s: %s", file_name, strerror(err));
        ASM_FREE(res.elements);
        fclose(fp);
        return (struct Asm_String_Builder){0};
    }

    if (fclose(fp) != 0) {
        int err = errno;
        asm_dprintERROR( "Failed to close file %s: %s", file_name, strerror(err));
        ASM_FREE(res.elements);
        res.elements = NULL;
        res.length = 0;
        return res;
    }

    return res;
}

ASM_DEF struct Asm_String_Builder asm_string_builder_get_from_string_view(struct Asm_String_View sv)
{
    struct Asm_String_Builder res = {0};
    res.length = sv.length;
    res.capacity = sv.length;
    res.elements = ASM_MALLOC(res.capacity);
    if (res.elements == NULL) {
        asm_dprintERROR("Memory allocation failed when creating sb from sv.");
        res.length = 0;
    }
    for (size_t i = 0; i < sv.length; i++) {
        res.elements[i] = sv.elements[i];
    }
    return res;
}

ASM_DEF struct Asm_String_View asm_string_view_chop_by_delimiter(struct Asm_String_View *sv, char delimiter)
{
    ASM_ASSERT(sv != NULL);
    ASM_ASSERT(sv->length == 0 || sv->elements != NULL);

    struct Asm_String_View res = {
        .length = 0,
        .elements = sv->elements,
    };

    if (sv->length == 0) {
        return res;
    }

    size_t i = 0;
    while (i < sv->length && sv->elements[i] != delimiter) {
        i++;
    }

    res.length = i;
    size_t consumed = i;
    if (consumed < sv->length) {
        consumed++; /* Skip the delimiter. */
    }

    sv->elements += consumed;
    sv->length -= consumed;

    // asm_dprintINFO("i: %zu", i);
    // asm_string_view_print(*sv);
    // asm_string_view_print(res);
    // ASM_ASSERT(0);
    return res;
}

ASM_DEF int asm_string_view_compare(struct Asm_String_View sv1, struct Asm_String_View sv2)
{
    size_t n = asm_min(sv1.length, sv2.length);

    for (size_t i = 0; i < n; ++i) {
        char a = sv1.elements[i];
        char b = sv2.elements[i];

        if (a != b) {
            return a < b ? -1 : 1;
        }
    }

    return (sv1.length > sv2.length) - (sv1.length < sv2.length);
}

ASM_DEF void asm_string_view_consume(struct Asm_String_View *sv, size_t n)
{
    sv->elements += n;
    sv->length -= n;
}

ASM_DEF int asm_string_view_digit(char ch)
{
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'z') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'Z') return ch - 'A' + 10;
    return -1;
}

ASM_DEF struct Asm_String_View asm_string_view_get_from_string_builder(struct Asm_String_Builder sb)
{
    return (struct Asm_String_View){
        .length = sb.length,
        .elements = sb.elements
    };
}

ASM_DEF int asm_string_view_in_sv_array(struct Asm_SV_Array sv_array, struct Asm_String_View sv)
{
    for (size_t i = 0; i < sv_array.length; i++) {
        if (0 == asm_string_view_compare(sv_array.elements[i], sv)) {
            return (int)i;
        }
    }

    return -1;
}

ASM_DEF void asm_string_view_print_imp(struct Asm_String_View sv, size_t padding)
{
    printf("%*.slength:   %zu\n", (int)padding, "", sv.length);
    printf("%*.selements: \"%.*s\"\n", (int)padding, "", (int)sv.length, sv.elements);
}

static size_t asm_string_view_skip_base_prefix(const char *text, size_t len,
                                      size_t i, size_t base)
{
    if (i >= len || len - i < 2 || text[i] != '0') {
        return i;
    }

    char ch = text[i + 1];
    if ((base == 2 && (ch == 'b' || ch == 'B')) ||
        (base == 8 && (ch == 'o' || ch == 'O')) ||
        (base == 16 && (ch == 'x' || ch == 'X'))) {
        return i + 2;
    }

    return i;
}

static uintmax_t asm_string_view_parse_integer(struct Asm_String_View *sv, size_t base, uintmax_t positive_limit, uintmax_t negative_limit, bool *negative)
{
    /* BY AI */
    *negative = false;
    if (base < 2 || base > 36) return 0;

    size_t i = asm_string_view_skip_space(*sv);
    if (i < sv->length && (sv->elements[i] == '+' || sv->elements[i] == '-')) {
        *negative = sv->elements[i] == '-';
        ++i;
    }
    if (*negative && negative_limit == 0) return 0;

    i = asm_string_view_skip_base_prefix(sv->elements, sv->length, i, base);

    uintmax_t limit = *negative ? negative_limit : positive_limit;
    uintmax_t cutoff = limit / base;
    uintmax_t last_digit = limit % base;
    uintmax_t value = 0;
    size_t start = i;

    for (; i < sv->length; ++i) {
        int digit = asm_string_view_digit(sv->elements[i]);
        if (digit < 0 || (size_t)digit >= base) break;

        uintmax_t d = (uintmax_t)digit;
        if (value > cutoff || (value == cutoff && d > last_digit)) {
            value = limit;
        } else {
            value = value * base + d;
        }
    }

    if (i != start) asm_string_view_consume(sv, i);
    return value;
}

ASM_DEF int asm_string_view_to_int(struct Asm_String_View *sv, size_t base)
{
    /* BY AI */
    const uintmax_t negative_limit = (uintmax_t)(-(INT_MIN + 1)) + 1;
    bool negative;
    uintmax_t value = asm_string_view_parse_integer(sv, base, INT_MAX, negative_limit, &negative);

    if (!negative) return (int)value;
    if (value == negative_limit) return INT_MIN;
    return -(int)value;
}

ASM_DEF size_t asm_string_view_to_size_t(struct Asm_String_View *sv, size_t base)
{
    /* BY AI */
    bool negative;
    return (size_t)asm_string_view_parse_integer(sv, base, SIZE_MAX, 0, &negative);
}

static bool asm_string_view_is_exp_marker(char ch, size_t base)
{
    /* BY AI */
    if (base <= 14) {
        return ch == 'e' || ch == 'E';
    } else if (base <= 25) {
        return ch == 'p' || ch == 'P';
    } else {
        return false;
    }
}

static long double asm_string_view_parse_real(struct Asm_String_View *sv, size_t base)
{
    /* BY AI */
    if (base < 2 || base > 25) {
        return 0.0L;
    }

    const char *text = sv->elements;
    const size_t len = sv->length;
    const long double radix = (long double)base;
    size_t i = asm_string_view_skip_space(*sv);

    bool negative = false;
    if (i < len && (text[i] == '+' || text[i] == '-')) {
        negative = text[i] == '-';
        ++i;
    }

    i = asm_string_view_skip_base_prefix(text, len, i, base);

    bool saw_digit = false;
    bool saw_point = false;
    long double mantissa = 0.0L;
    long double place = 1.0L;
    long double radix_exp = 0.0L;

    /* Normalize as we scan so a long mantissa doesn't overflow. */
    for (; i < len; ++i) {
        char ch = text[i];
        if (asm_string_view_is_exp_marker(ch, base)) {
            break;
        }
        if (ch == '.' && !saw_point) {
            saw_point = true;
            continue;
        }
        int digit = asm_string_view_digit(ch);
        if (digit < 0 || (size_t)digit >= base) {
            break;
        }
        saw_digit = true;

        if (mantissa == 0.0L) {
            /* Count fractional places up to the first nonzero digit. */
            if (saw_point) {
                radix_exp -= 1.0L;
            }
            mantissa = (long double)digit;
        } else {
            if (!saw_point) {
                radix_exp += 1.0L;
            }
            place /= radix;
            mantissa += (long double)digit * place;
        }
    }

    if (!saw_digit) {
        return 0.0L;
    }

    long double explicit_exp = 0.0L;
    if (i < len && asm_string_view_is_exp_marker(text[i], base)) {
        ++i;
        bool exp_negative = false;
        if (i < len && (text[i] == '+' || text[i] == '-')) {
            exp_negative = text[i] == '-';
            ++i;
        }

        size_t exp_start = i;
        while (i < len && text[i] >= '0' && text[i] <= '9') {
            /* Keep scanning after the exponent is too large to matter. */
            if (explicit_exp < LDBL_MAX / 16.0L) {
                explicit_exp = explicit_exp * 10.0L + (text[i] - '0');
            }
            ++i;
        }
        if (i == exp_start) {
            return 0.0L;
        }
        if (exp_negative) {
            explicit_exp = -explicit_exp;
        }
    }

    /* Commit only after validating the mantissa and any exponent. */
    asm_string_view_consume(sv, i);
    if (mantissa == 0.0L) {
        return negative ? -0.0L : 0.0L;
    }

    /* Combine the scales before applying either one. */
    long double binary_exp;
    if (base <= 14) {
        binary_exp = (radix_exp + explicit_exp) * log2l(radix);
    } else {
        long double bits_per_digit = base == 16 ? 4.0L : log2l(radix);
        binary_exp = radix_exp * bits_per_digit + explicit_exp;
    }

    long double whole;
    long double fraction = modfl(binary_exp, &whole);
    long double value;

    if (whole >= (long double)INT_MAX) {
        value = HUGE_VALL;
    } else if (whole <= (long double)INT_MIN) {
        value = 0.0L;
    } else {
        value = ldexpl(mantissa * exp2l(fraction), (int)whole);
    }

    return negative ? -value : value;
}

ASM_DEF float asm_string_view_to_float(struct Asm_String_View *sv, size_t base)
{
    /* BY AI */
    long double value = asm_string_view_parse_real(sv, base);

    if (value > FLT_MAX) return HUGE_VALF;
    if (value < -FLT_MAX) return -HUGE_VALF;
    return (float)value;
}

ASM_DEF size_t asm_string_view_skip_space(struct Asm_String_View sv)
{
    size_t i = 0;

    while (i < sv.length &&
           strchr(" \t\n\r\f\v", sv.elements[i]) != NULL &&
           sv.elements[i] != '\0') {
        ++i;
    }

    return i;
}

ASM_DEF double asm_string_view_to_double(struct Asm_String_View *sv, size_t base)
{
    /* BY AI */
    long double value = asm_string_view_parse_real(sv, base);

    if (value > DBL_MAX) return HUGE_VAL;
    if (value < -DBL_MAX) return -HUGE_VAL;
    return (double)value;
}




#endif /*ALMOG_STRING_MANIPULATION_IMPLEMENTATION*/

