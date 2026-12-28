#define _DEFAULT_SOURCE 1
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#ifndef TEST_OUTPUT
#define TEST_OUTPUT "out"
#endif
static unsigned failures;
static FILE *output;

static void check(const char *name, const char *actual, int count,
                  const char *expected)
{
    size_t length = 0;
    while (length < 128 && actual[length]) length++;
    if (length != strlen(expected) || count != (int)strlen(expected) ||
        memcmp(actual, expected, length)) {
        fprintf(output, "FAIL %s: [%.*s], length %d\n", name, (int)length, actual, count);
        failures++;
    }
}

static int format(char *buffer, size_t size, const char *pattern, ...)
{
    int result;
    va_list args;
    va_start(args, pattern);
    result = vsnprintf(buffer, size, pattern, args);
    va_end(args);
    return result;
}

int main(void)
{
    char buffer[128];
    wchar_t wide_buffer[128];
    struct { char before; char text[6]; char after; } small;
    unsigned long long parsed_unsigned = 0;
    long long parsed_signed = 0;
    unsigned parsed_tail = 0;
    double floating = 0;
    int count;
    output = fopen(TEST_OUTPUT, "w+");
    if (!output) return 1;

    /* Exercise the FILE formatter as well as the separate string variants. */
    fprintf(output, "file64=%llu|%lld|%u\n", ULLONG_MAX, LLONG_MIN, 77U);
    fflush(output);
    rewind(output);
    if (!fgets(buffer, sizeof(buffer), output) ||
        strcmp(buffer, "file64=18446744073709551615|-9223372036854775808|77\n"))
        failures++;
    rewind(output);
    if (fscanf(output, "file64=%llu|%lld|%u", &parsed_unsigned,
               &parsed_signed, &parsed_tail) != 3 || parsed_unsigned != ULLONG_MAX ||
        parsed_signed != LLONG_MIN || parsed_tail != 77U) failures++;
    fseek(output, 0, SEEK_END);

    count = snprintf(buffer, sizeof(buffer), "%llu|%u", 0ULL, 77U);
    check("zero", buffer, count, "0|77");
    count = snprintf(buffer, sizeof(buffer), "%llu|%u", 4294967296ULL, 77U);
    check("above32", buffer, count, "4294967296|77");
    count = snprintf(buffer, sizeof(buffer), "%llu|%u", ULLONG_MAX, 77U);
    check("unsigned maximum", buffer, count, "18446744073709551615|77");
    count = snprintf(buffer, sizeof(buffer), "%lld|%d", LLONG_MIN, -7);
    check("signed minimum", buffer, count, "-9223372036854775808|-7");
    count = snprintf(buffer, sizeof(buffer), "%016llx|%u", 0x100000001ULL, 77U);
    check("hexadecimal", buffer, count, "0000000100000001|77");
    count = snprintf(buffer, sizeof(buffer), "%.*llu|%u", 12, 4294967296ULL, 77U);
    check("precision", buffer, count, "004294967296|77");
    count = format(buffer, sizeof(buffer), "%lld/%llX/%u", -7LL, 0x100000001ULL, 9U);
    check("va_list", buffer, count, "-7/100000001/9");
    parsed_unsigned = 0; parsed_signed = 0; parsed_tail = 0;
    if (sscanf("18446744073709551615|-9223372036854775808|77", "%llu|%lld|%u",
               &parsed_unsigned, &parsed_signed, &parsed_tail) != 3 ||
        parsed_unsigned != ULLONG_MAX || parsed_signed != LLONG_MIN || parsed_tail != 77U)
        failures++;
    count = snprintf(buffer, sizeof(buffer), "%.2f", 1.25);
    check("floating", buffer, count, "1.25");
    if (sscanf(buffer, "%lf", &floating) != 1 || floating != 1.25) failures++;
    count = swprintf(wide_buffer, 128, L"%llu|%lld|%u", ULLONG_MAX, LLONG_MIN, 77U);
    if (count != 44 || wcscmp(wide_buffer, L"18446744073709551615|-9223372036854775808|77")) failures++;
    parsed_unsigned = 0; parsed_signed = 0; parsed_tail = 0;
    if (swscanf(wide_buffer, L"%llu|%lld|%u", &parsed_unsigned, &parsed_signed,
                &parsed_tail) != 3 || parsed_unsigned != ULLONG_MAX ||
        parsed_signed != LLONG_MIN || parsed_tail != 77U) failures++;
    {
        FILE *wide_file = fopen(TEST_OUTPUT ".wide", "w+");
        if (!wide_file) failures++;
        else {
            if (fwprintf(wide_file, L"%llu|%lld|%u", ULLONG_MAX, LLONG_MIN, 77U) != 44)
                failures++;
            fflush(wide_file); rewind(wide_file);
            parsed_unsigned = 0; parsed_signed = 0; parsed_tail = 0;
            if (fwscanf(wide_file, L"%llu|%lld|%u", &parsed_unsigned, &parsed_signed,
                        &parsed_tail) != 3 || parsed_unsigned != ULLONG_MAX ||
                parsed_signed != LLONG_MIN || parsed_tail != 77U) failures++;
            fclose(wide_file);
        }
    }
#ifdef __NEWLIB__
    count = sniprintf(buffer, sizeof(buffer), "%llu|%u", ULLONG_MAX, 77U);
    check("integer-only", buffer, count, "18446744073709551615|77");
    parsed_unsigned = 0; parsed_tail = 0;
    if (siscanf(buffer, "%llu|%u", &parsed_unsigned, &parsed_tail) != 2 ||
        parsed_unsigned != ULLONG_MAX || parsed_tail != 77U) failures++;
#endif

    small.before = 'A'; small.after = 'Z';
    count = format(small.text, sizeof(small.text), "%llu", ULLONG_MAX);
    if (count != 20 || memcmp(small.text, "18446", sizeof(small.text)) ||
        small.before != 'A' || small.after != 'Z') failures++;
    fprintf(output, "failures=%u\n%s\n", failures, failures ? "FAILED" : "OK");
    fclose(output);
    return failures ? 1 : 0;
}
