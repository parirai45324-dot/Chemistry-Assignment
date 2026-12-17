
#include <stdio.h>
#include <math.h>

/* Clear leftover characters from input buffer */
static void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Read a valid number >= min */
static double read_num(const char *prompt, double min)
{
    double v;
    int status;
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        status = scanf("%lf", &v);
        if (status == EOF) {
            return min;
        }
        if (status == 1 && v >= min) {
            clear_stdin();
            return v;
        }
        clear_stdin();
        printf("  Invalid input. Enter a number not less than %g.\n", min);
    }
}

/* {viscosity at 100 C, L, H}: abridged from ASTM D2270 Table 1 */
static const double T[][3] = {
    {2,7.994,6.394},{2.5,11.45,9.063},{3,15.49,12.15},{3.5,20.09,15.66},{4,25.32,19.56},
    {4.5,31.96,23.81},{5,40.23,28.49},{5.5,49.09,33.34},{6,57.97,38.19},{6.5,67.12,43.18},
    {7,78.00,48.57},{7.5,88.85,53.98},{8,100.0,59.60},{8.5,111.5,65.32},{9,123.3,71.10},
    {9.5,135.3,76.91},{10,147.7,82.87},{11,173.9,95.19},{12,201.9,108.0},{13,231.9,121.5},
    {14,263.3,135.4},{15,296.5,149.7},{16,331.9,164.6},{17,369.4,180.2},{18,408.6,196.2},
    {19,449.9,212.7},{20,493.2,229.5},{22,585.2,264.9},{24,683.9,301.8},{26,790.4,340.5},
    {28,904.1,380.6},{30,1023,421.7},{35,1356,532.5},{40,1730,651.8},{45,2152,780.9},
    {50,2618,919.6},{55,3126,1066},{60,3676,1222},{65,4268,1386},{70,4905,1558}
};

static double viscosity_index(double u, double y)
{
    double L = 0.0, H = 0.0, f, n;
    int i, rows = (int)(sizeof(T) / sizeof(T[0]));

    if (y > 70.0) {
        L = 0.8353 * y * y + 14.67 * y - 216.0;
        H = 0.1684 * y * y + 11.85 * y - 97.0;
    } else {
        for (i = 1; i < rows; i++) {
            if (y <= T[i][0]) {
                f = (y - T[i - 1][0]) / (T[i][0] - T[i - 1][0]);
                L = T[i - 1][1] + f * (T[i][1] - T[i - 1][1]);
                H = T[i - 1][2] + f * (T[i][2] - T[i - 1][2]);
                break;
            }
        }
    }

    if (u >= H) {
        return (L - u) / (L - H) * 100.0;
    }
    n = (log10(H) - log10(u)) / log10(y);
    return (pow(10.0, n) - 1.0) / 0.00715 + 100.0;
}

static double lubricant(int no)
{
    double v40, v100, flash, fire, cloud, pour, vi;

    printf("\n--- Lubricant %d ---\n", no);
    v40 = read_num("Kinematic viscosity at 40 C (cSt): ", 0.0001);
    for (;;) {
        v100 = read_num("Kinematic viscosity at 100 C (cSt, at least 2): ", 2.0);
        if (v100 < v40) break;
        printf("  Viscosity at 100 C must be lower than at 40 C.\n");
    }

    flash = read_num("Flash point (C): ", -100.0);
    fire  = read_num("Fire point (C): ", -100.0);
    cloud = read_num("Cloud point (C): ", -100.0);
    pour  = read_num("Pour point (C): ", -100.0);

    vi = viscosity_index(v40, v100);

    printf("\nViscosity ratio (40 C / 100 C) = %.2f\n", v40 / v100);
    printf("Viscosity index = %.0f\n", vi);
    printf("Flash point = %.1f C, Fire point = %.1f C -> %s\n", flash, fire,
           fire > flash ? "Valid: fire point is higher"
                        : "Check data: fire point should be higher");
    printf("Cloud point = %.1f C, Pour point = %.1f C -> %s\n", cloud, pour,
           cloud > pour ? "Valid: cloud point is higher"
                        : "Check data: cloud point should be higher");
    return vi;
}

int main(void)
{
    double a, b;
    printf("=== Lubricant Property Calculator ===\n");
    a = lubricant(1);
    b = lubricant(2);

    printf("\n=== Comparison ===\n");
    if (fabs(a - b) < 0.5) {
        printf("Both lubricants have about the same VI.\n");
    } else {
        printf("Lubricant %d has the higher viscosity index (%.0f vs %.0f).\n",
               a > b ? 1 : 2, a > b ? a : b, a > b ? b : a);
    }
    return 0;
}
