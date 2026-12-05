#include "student.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int read_line(const char *prompt, char *buffer, size_t size)
{
    size_t len;
    int ch;

    if (prompt) {
        printf("%s", prompt);
        fflush(stdout);
    }

    if (!fgets(buffer, (int)size, stdin))
        return 0;

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    return 1;
}

int read_int(const char *prompt, int *value)
{
    char line[128], *end;
    long n;

    if (!read_line(prompt, line, sizeof(line)))
        return 0;

    errno = 0;
    n = strtol(line, &end, 10);
    while (*end == ' ' || *end == '\t') end++;
    if (line[0] == '\0' || *end != '\0' || errno == ERANGE ||
        n < -2147483647L - 1 || n > 2147483647L)
        return -1;

    *value = (int)n;
    return 1;
}

int read_float(const char *prompt, float *value)
{
    char line[128], *end;
    float n;

    if (!read_line(prompt, line, sizeof(line)))
        return 0;

    errno = 0;
    n = strtof(line, &end);
    while (*end == ' ' || *end == '\t') end++;
    if (line[0] == '\0' || *end != '\0' || errno == ERANGE)
        return -1;

    *value = n;
    return 1;
}

char read_choice(const char *prompt)
{
    char line[32];
    if (!read_line(prompt, line, sizeof(line)))
        return 'e';
    return line[0] ? line[0] : '\0';
}
