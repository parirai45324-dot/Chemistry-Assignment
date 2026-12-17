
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

typedef struct { const char *name, *alias, *type, *monomer, *prop, *use; int bio; } Polymer;
#define TP "Thermoplastic"
#define TS "Thermosetting"
#define EL "Synthetic rubber (elastomer), thermosetting after vulcanisation"

static const Polymer P[] = {
 {"PVC","polyvinyl chloride",TP,"Vinyl chloride","Rigid, chemical resistant, electrical insulator","Pipes, cable insulation, window frames",0},
 {"PMMA","acrylic",TP,"Methyl methacrylate","Transparent, light, weather resistant","Lenses, aircraft windows, signboards",0},
 {"Teflon","ptfe",TP,"Tetrafluoroethylene","Heat and chemical resistant, very low friction","Non-stick coatings, gaskets, bearings",0},
 {"Nylon-6","nylon 6",TP,"Caprolactam","Strong, tough, abrasion resistant","Gears, ropes, tyre cords",0},
 {"Nylon-6,6","nylon 66",TP,"Hexamethylenediamine and adipic acid","High strength and melting point","Bearings, gears, textile fibres",0},
 {"Polyester","pet",TP " (PET type; unsaturated polyesters are thermosetting)","Ethylene glycol and terephthalic acid","Strong, crease and moisture resistant","Fibres, bottles, films",0},
 {"Phenol-formaldehyde resin","bakelite",TS,"Phenol and formaldehyde","Hard, heat resistant, insulator","Switches, plugs, handles",0},
 {"Urea-formaldehyde resin","uf resin",TS,"Urea and formaldehyde","Hard, light coloured, good insulator","Adhesives, plywood, electrical fittings",0},
 {"Buna-N","nitrile rubber",EL,"1,3-Butadiene and acrylonitrile","Oil and fuel resistant","Oil seals, fuel hoses, gaskets",0},
 {"Buna-S","sbr",EL,"1,3-Butadiene and styrene","Abrasion resistant, high load capacity","Tyres, footwear, conveyor belts",0},
 {"PLA","polylactic acid",TP,"Lactic acid","Biodegradable, stiff, compostable","Packaging, 3D printing, sutures",1},
 {"PHBV","phbv",TP,"3-Hydroxybutanoic and 3-hydroxypentanoic acid","Biodegradable, tough","Packaging, orthopaedic devices",1},
 {"PGA","polyglycolic acid",TP,"Glycolic acid","Biodegradable, strong fibre","Absorbable surgical sutures",1},
 {"Nylon-2-nylon-6","nylon 2 nylon 6",TP,"Glycine and aminocaproic acid","Biodegradable polyamide","Biomedical materials",1},
};
#define N ((int)(sizeof P / sizeof P[0]))

/* compare ignoring case, spaces, hyphens and commas */
static void clean(const char *s, char *d)
{
    for (; *s; s++)
        if (isalnum((unsigned char)*s)) *d++ = (char)tolower((unsigned char)*s);
    *d = '\0';
}

static void show(const Polymer *p)
{
    printf("\nPolymer      : %s\nType         : %s\nMonomer(s)   : %s\nProperties   : %s\nApplications : %s\nBiodegradable: %s\n",
           p->name, p->type, p->monomer, p->prop, p->use, p->bio ? "Yes" : "No (not readily)");
}

int main(void)
{
    char in[100], a[100], b[100];
    int c, found, i;

    for (;;) {
        printf("\n1. Search a polymer\n2. List all polymers\n3. List biodegradable polymers\n0. Exit\n");
        c = (int)read_num("Choice: ", 0);
        found = 0;
        if (c == 0) break;
        if (c == 1) {
            read_line("Polymer name: ", in, sizeof in);
            clean(in, a);
            for (i = 0; i < N && !found; i++) {
                clean(P[i].name, b);
                found = strcmp(a, b) == 0;
                if (!found) { clean(P[i].alias, b); found = strcmp(a, b) == 0; }
                if (found) show(&P[i]);
            }
            if (!found) printf("Polymer not found. Use option 2 to see the names.\n");
        } else if (c == 2 || c == 3) {
            for (i = 0; i < N; i++)
                if (c == 2 || P[i].bio) printf("  %-28s %s\n", P[i].name, P[i].type);
        } else printf("Invalid choice.\n");
    }
    return 0;
}
