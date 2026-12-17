
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

static void read_line(const char *prompt, char *buf, size_t n)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)n, stdin)) { printf("\n"); exit(0); }
    buf[strcspn(buf, "\r\n")] = '\0';
}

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
#define POS 1e-12   

int main(void)
{
    printf("=== Water Hardness by EDTA Titration ===\n");
    double s = read_num("Volume of water sample (mL): ", POS);
    double v = read_num("Volume of EDTA consumed (mL): ", 0);
    double m = read_num("Molarity of EDTA (mol/L): ", POS);
    double h = v * m * 100000.0 / s;

    printf("\nTotal hardness = %.2f mg/L (ppm) as CaCO3\n", h);
    printf("Category: %s\n", h <= 60 ? "Soft" : h <= 120 ? "Moderately hard"
                           : h <= 180 ? "Hard" : "Very hard");

    printf("\n=== Temporary and Permanent Hardness ===\n");
    double t = read_num("Temporary hardness (ppm): ", 0);
    double p = read_num("Permanent hardness (ppm): ", 0);
    if (t + p == 0)
        printf("Total is zero, so percentages are not defined.\n");
    else
        printf("Total = %.2f ppm\nTemporary = %.2f %%\nPermanent = %.2f %%\n",
               t + p, 100 * t / (t + p), 100 * p / (t + p));
    return 0;
}
