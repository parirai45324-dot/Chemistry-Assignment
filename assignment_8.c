#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

/* Read one line of text; exit cleanly if input ends. */
static void read_line(const char *prompt, char *buf, size_t n)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)n, stdin)) { printf("\n"); exit(0); }
    buf[strcspn(buf, "\r\n")] = '\0';
}

/* Read a number that is >= min, asking again if the entry is invalid. */
static double read_num(const char *prompt, double min)
{
    char buf[128], *end;
    double v;
    for (;;) {
        read_line(prompt, buf, sizeof buf);
        v = strtod(buf, &end);
        while (isspace((unsigned char)*end)) end++;
        if (end != buf && *end == '\0' && isfinite(v) && v >= min) return v;
        printf("  Invalid input. Enter a number not less than %g.\n", min);
    }
}
#define POS 1e-12   /* smallest value accepted where zero is not allowed */

typedef struct { double lo, hi; const char *group; } Band;

static const Band B[] = {
    {3200, 3600, "O-H (alcohol / phenol)"},
    {3300, 3500, "N-H (amine / amide)"},
    {2500, 3300, "O-H (carboxylic acid, broad)"},
    {2850, 3000, "C-H (alkane)"},
    {2210, 2260, "C#N (nitrile)"},
    {2100, 2260, "C#C (alkyne)"},
    {1670, 1750, "C=O (carbonyl)"},
    {1620, 1680, "C=C (alkene)"},
    {1450, 1600, "C=C (aromatic ring)"},
    {1000, 1300, "C-O (alcohol / ether / ester)"},
};
#define N ((int)(sizeof B / sizeof B[0]))

int main(void)
{
    int c, found, i;
    double w;

    for (;;) {
        printf("\n1. Identify an IR peak\n2. Show reference table\n0. Exit\n");
        c = (int)read_num("Choice: ", 0);
        found = 0;

        if (c == 0) break;

        if (c == 1) {
            w = read_num("Peak wavenumber (cm^-1): ", POS);
            printf("Probable functional group(s):\n");
            for (i = 0; i < N; i++)
                if (w >= B[i].lo && w <= B[i].hi) {
                    printf("  %s\n", B[i].group);
                    found = 1;
                }
            if (!found) printf("  No match in the table.\n");
        } else if (c == 2) {
            for (i = 0; i < N; i++)
                printf("  %4.0f - %4.0f  %s\n", B[i].lo, B[i].hi, B[i].group);
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
