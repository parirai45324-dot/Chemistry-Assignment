/* Assignment 2: Boiler Water Softening | BT-101 Engineering Chemistry */
#include <stdio.h>
#include <stdlib.h>

#define POS 1e-12 /* smallest value accepted where zero is not allowed */

/* Clear remaining characters in the input buffer up to newline */
static void clear_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* Read a valid floating-point number >= min */
static double read_num(const char *prompt, double min)
{
    double val;
    int status;
    char extra;

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        status = scanf("%lf", &val);
        if (status == EOF) {
            printf("\n");
            exit(0);
        }

        if (status == 1) {
            /* Check if any trailing non-whitespace junk exists (e.g., "12abc") */
            extra = (char)getchar();
            if (extra == '\n' || extra == EOF) {
                if (val >= min) {
                    return val;
                }
            } else {
                clear_buffer();
            }
        } else {
            clear_buffer();
        }

        printf("  Invalid input. Enter a number not less than %g.\n", min);
    }
}

/* Read a valid integer menu choice */
static int read_choice(const char *prompt)
{
    int choice;
    int status;
    char extra;

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        status = scanf("%d", &choice);
        if (status == EOF) {
            printf("\n");
            exit(0);
        }

        if (status == 1) {
            extra = (char)getchar();
            if (extra == '\n' || extra == EOF) {
                return choice;
            }
            clear_buffer();
        } else {
            clear_buffer();
        }

        printf("  Invalid choice. Enter an integer between 0 and 5.\n");
    }
}

static void lime_soda(void)
{
    const char *name[] = {
        "Ca(HCO3)2", "Mg(HCO3)2", "CaCl2", "CaSO4", "MgCl2", "MgSO4"
    };
    const double factor[] = {
        100.0 / 162.0, 100.0 / 146.0, 100.0 / 111.0,
        100.0 / 136.0, 100.0 / 95.0,  100.0 / 120.0
    };
    const double lime_k[] = {1.0, 2.0, 0.0, 0.0, 1.0, 1.0};
    const double soda_k[] = {0.0, 0.0, 1.0, 1.0, 1.0, 1.0};

    double lime = 0.0, soda = 0.0;
    double litres, salt_mg, eq;
    int i;
    char prompt[80];

    litres = read_num("Volume of water (litres): ", POS);
    printf("Enter each salt in mg/L (0 if absent).\n");

    for (i = 0; i < 6; i++) {
        sprintf(prompt, "  %s: ", name[i]);
        salt_mg = read_num(prompt, 0.0);
        eq = salt_mg * factor[i];
        lime += lime_k[i] * eq;
        soda += soda_k[i] * eq;
    }

    lime *= (74.0 / 100.0) * (litres / 1e6);  /* kg of Ca(OH)2 */
    soda *= (106.0 / 100.0) * (litres / 1e6); /* kg of Na2CO3  */

    printf("\nLime required  = %.4f kg\n", lime);
    printf("Soda required  = %.4f kg\n", soda);
    printf("Total chemical = %.4f kg (theoretical, 100%% purity)\n", lime + soda);
}

int main(void)
{
    int c;

    while (1) {
        printf("\n1. Calculate lime and soda requirement\n"
               "2. Lime-Soda process\n"
               "3. Zeolite process\n"
               "4. Ion Exchange process\n"
               "5. Compare all\n"
               "0. Exit\n");

        c = read_choice("Choice: ");

        if (c == 0) {
            break;
        } else if (c == 1) {
            lime_soda();
        } else if (c == 2) {
            printf("\nPrinciple: Ca(OH)2 and Na2CO3 turn hardness salts into insoluble CaCO3 and Mg(OH)2, which are filtered off.\n"
                   "Advantages: economical, suits large volumes, raises pH and so reduces corrosion.\n");
        } else if (c == 3) {
            printf("\nPrinciple: sodium zeolite (Na2Ze) exchanges Na+ for Ca2+ and Mg2+. It is regenerated with 10%% NaCl.\n"
                   "Advantages: residual hardness about 10 ppm, compact, no sludge, easy to regenerate.\n");
        } else if (c == 4) {
            printf("\nPrinciple: cation resin swaps cations for H+, anion resin swaps anions for OH-. Regenerated with acid and alkali.\n"
                   "Advantages: very low residual hardness (about 2 ppm), treats acidic or alkaline water, gives demineralised water.\n");
        } else if (c == 5) {
            printf("\n%-14s %-22s %-18s %s\n"
                   "%-14s %-22s %-18s %s\n"
                   "%-14s %-22s %-18s %s\n"
                   "%-14s %-22s %-18s %s\n",
                   "Method", "Residual hardness", "Sludge", "Cost",
                   "Lime-Soda", "15-50 ppm (hot)", "Large", "Low",
                   "Zeolite", "about 10 ppm", "None", "Moderate",
                   "Ion Exchange", "about 2 ppm", "None", "High");
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
