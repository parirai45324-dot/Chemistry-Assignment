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

/* subshells in Aufbau (n+l) order */
static const char *SUB[] = {"1s","2s","2p","3s","3p","4s","3d","4p","5s","4d",
                            "5p","6s","4f","5d","6p","7s","5f","6d","7p"};
#define NS 19

static void configure(int z, int e[NS])
{
    int i, cap;
    char l;
    for (i = 0; i < NS; i++) {
        l = SUB[i][1];
        cap = l == 's' ? 2 : l == 'p' ? 6 : l == 'd' ? 10 : 14;
        e[i] = z > cap ? cap : z;
        z -= e[i];
    }
}

/* observed exceptions: {Z, from subshell, to subshell, electrons moved} */
static int apply_exceptions(int z, int e[NS])
{
    static const int X[][4] = {
        {24,5,6,1},{29,5,6,1},{41,8,9,1},{42,8,9,1},{44,8,9,1},{45,8,9,1},{46,8,9,2},
        {47,8,9,1},{57,12,13,1},{58,12,13,1},{64,12,13,1},{78,11,13,1},{79,11,13,1},
        {89,16,17,1},{90,16,17,2},{91,16,17,1},{92,16,17,1},{93,16,17,1},{96,16,17,1},
        {103,17,18,1}
    };
    size_t i;
    for (i = 0; i < sizeof X / sizeof X[0]; i++) {
        if (X[i][0] == z) {
            e[X[i][1]] -= X[i][3];
            e[X[i][2]] += X[i][3];
            return 1;
        }
    }
    return 0;
}

static void print_config(const int e[NS])
{
    int i;
    for (i = 0; i < NS; i++)
        if (e[i]) printf("%s%d ", SUB[i], e[i]);
}

static int period_of(int z)
{
    return z <= 2 ? 1 : z <= 10 ? 2 : z <= 18 ? 3 : z <= 36 ? 4 : z <= 54 ? 5 : z <= 86 ? 6 : 7;
}

static char block_of(int z)
{
    if ((z >= 58 && z <= 71) || (z >= 90 && z <= 103)) return 'f';
    if ((z >= 21 && z <= 30) || (z >= 39 && z <= 48) || z == 57 ||
        (z >= 72 && z <= 80) || z == 89 || (z >= 104 && z <= 112)) return 'd';
    if ((z >= 5 && z <= 10) || (z >= 13 && z <= 18) || (z >= 31 && z <= 36) ||
        (z >= 49 && z <= 54) || (z >= 81 && z <= 86) || (z >= 113 && z <= 118)) return 'p';
    return 's';
}

/* s,p: outermost shell; d: ns + (n-1)d; f: ns + (n-1)d + (n-2)f */
static int valence(int z, const int e[NS])
{
    int n = period_of(z), v = 0, i, shell;
    char b = block_of(z), l;
    for (i = 0; i < NS; i++) {
        shell = SUB[i][0] - '0';
        l = SUB[i][1];
        if (shell == n && (l == 's' || l == 'p')) v += e[i];
        if ((b == 'd' || b == 'f') && l == 'd' && shell == n - 1) v += e[i];
        if (b == 'f' && l == 'f' && shell == n - 2) v += e[i];
    }
    return v;
}

int main(void)
{
    static const char *SYM[] = {"H","He","Li","Be","B","C","N","O","F","Ne",
                                "Na","Mg","Al","Si","P","S","Cl","Ar","K","Ca"};
    int e[NS];
    int c, z, i;
    double d;
    char b;
    char s[80];

    for (;;) {
        printf("\n1. Analyse an element\n2. Table of first 20 elements\n0. Exit\n");
        c = (int)read_num("Choice: ", 0);
        if (c == 0) break;

        if (c == 1) {
            d = read_num("Atomic number (1-118): ", 1);
            if (d > 118 || d != floor(d)) {
                printf("Enter a whole number from 1 to 118.\n");
                continue;
            }
            z = (int)d;
            b = block_of(z);
            configure(z, e);
            printf("\nAufbau configuration : "); print_config(e);
            if (apply_exceptions(z, e)) {
                printf("\nObserved (exception) : ");
                print_config(e);
            }
            printf("\nPeriod : %d\nBlock  : %c\nValence electrons : %d\n", period_of(z), b, valence(z, e));
            printf("Classification : %s\n",
                   b == 'f' ? "Inner-transition element" :
                   (z == 30 || z == 48 || z == 80 || z == 112) ? "d-block (not a true transition element)" :
                   b == 'd' ? "Transition element" : "Representative element");
        } else if (c == 2) {
            printf("\n%-4s %-6s %-30s %s\n", "Z", "Symbol", "Configuration", "Valence e-");
            for (z = 1; z <= 20; z++) {
                s[0] = '\0';
                configure(z, e);
                for (i = 0; i < NS; i++)
                    if (e[i]) sprintf(s + strlen(s), "%s%d ", SUB[i], e[i]);
                printf("%-4d %-6s %-30s %d\n", z, SYM[z-1], s, valence(z, e));
            }
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
