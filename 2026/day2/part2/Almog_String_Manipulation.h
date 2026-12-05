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

#define asm_string_view_from_CLIT(lit) {.length = sizeof(lit) - 1, .elements = (lit)}

#ifndef ASM_DEF
    #ifdef ASM_DEF_STATIC
        #define ASM_DEF static
    #else
        #define ASM_DEF extern
    #endif
#endif


ASM_DEF struct Asm_String_Builder   asm_string_builder_get_from_file_name(char *file_name);

ASM_DEF struct Asm_String_View      asm_string_view_chop_by_delimiter(struct Asm_String_View *sv, char delimiter);
ASM_DEF void                        asm_string_view_consume(struct Asm_String_View *sv, size_t n);
ASM_DEF int                         asm_string_view_digit(char ch);
ASM_DEF struct Asm_String_View      asm_string_view_get_from_string_builder(struct Asm_String_Builder sb);
                                    #define asm_string_view_print(sv) do {asm_dprintINFO("%s:", #sv); asm_string_view_print_imp((sv), 11);} while (0)
ASM_DEF void                        asm_string_view_print_imp(struct Asm_String_View sv, size_t padding);
ASM_DEF size_t                      asm_string_view_skip_space(struct Asm_String_View sv);
ASM_DEF void                        ams_string_view_swap_chars(struct Asm_String_View sv, size_t index1, size_t index2);
ASM_DEF double                      asm_string_view_to_double(struct Asm_String_View *sv, size_t base);
ASM_DEF float                       asm_string_view_to_float(struct Asm_String_View *sv, size_t base);
ASM_DEF int                         asm_string_view_to_int(struct Asm_String_View *sv, size_t base);
ASM_DEF size_t                      asm_string_view_to_size_t(struct Asm_String_View *sv, size_t base);

#endif /*ALMOG_STRING_MANIPULATION_H_*/

#ifdef ALMOG_STRING_MANIPULATION_IMPLEMENTATION
#undef ALMOG_STRING_MANIPULATION_IMPLEMENTATION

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

ASM_DEF void ams_string_view_swap_chars(struct Asm_String_View sv, size_t index1, size_t index2)
{
    ASM_ASSERT(index1 < sv.length);
    ASM_ASSERT(index2 < sv.length);

    if (index1 == index2) {
        return;
    }

    char temp = sv.elements[index1];
    sv.elements[index1] = sv.elements[index2];
    sv.elements[index2] = temp;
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

