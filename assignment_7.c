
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
    for (;;) {
        read_line(prompt, buf, sizeof buf);
        double v = strtod(buf, &end);
        while (isspace((unsigned char)*end)) end++;
        if (end != buf && *end == '\0' && isfinite(v) && v >= min) return v;
        printf("  Invalid input. Enter a number not less than %g.\n", min);
    }
}
#define POS 1e-12   /* smallest value accepted where zero is not allowed */

int main(void)
{
    printf("=== Beer-Lambert Law: c = A / (e * l) ===\n");
    double a = read_num("Absorbance A: ", 0);
    double e = read_num("Molar absorptivity (L mol^-1 cm^-1): ", POS);
    double l = read_num("Path length (cm): ", POS);

    printf("\nConcentration = %.6e mol/L\n", a / (e * l));
    return 0;
}
