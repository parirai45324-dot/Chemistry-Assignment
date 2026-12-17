# Engineering Chemistry Programs in C (BT-101)

Eight console programs on water chemistry, lubricants, polymers, atomic structure and spectroscopy.

## Programs

| Source | Topic | What it does |
|--------|-------|--------------|
| `assignment_1.c` | Water hardness | Total hardness from EDTA titration, then percentage of temporary and permanent hardness |
| `assignment_2.c` | Boiler water softening | Lime and soda requirement; explains and compares softening methods (menu) |
| `assignment_3.c` | Lubricant properties | Viscosity index, flash/fire and cloud/pour point checks for two lubricants, then compares them |
| `assignment_4.c` | Polymers | Searches and lists 14 polymers, including biodegradable ones (menu) |
| `assignment_5.c` | Electronic configuration | Configuration, period, block, valence electrons and classification; table of the first 20 elements (menu) |
| `assignment_6.c` | Wavelength conversion | Converts wavelength (µm) to frequency and wavenumber |
| `assignment_7.c` | Beer-Lambert law | Concentration from absorbance, molar absorptivity and path length |
| `assignment_8.c` | IR spectroscopy | Identifies functional groups from a peak; shows the reference table (menu) |

In menu programs, enter `0` to exit.

## Sample inputs and results

| Program | Input | Result |
|---------|-------|--------|
| 1 | 50 mL sample, 10 mL EDTA, 0.01 M; then 150 and 50 ppm | 200.00 ppm, very hard; 75 % temporary, 25 % permanent |
| 2 | Option 1: 1000 L, Ca(HCO₃)₂ 162, CaSO₄ 136 mg/L, others 0 | Lime 0.0740 kg, soda 0.1060 kg |
| 3 | ν40 = 100 cSt, ν100 = 10 cSt | Viscosity index 74 |
| 4 | Option 1: `bakelite` | Phenol-formaldehyde resin, thermosetting |
| 5 | Option 1: Z = 26 | Period 4, d-block, 8 valence electrons |
| 6 | 5 µm | 5.9960 × 10¹³ Hz, 2000 cm⁻¹ |
| 7 | A = 0.5, ε = 5000, l = 1 cm | 1.0 × 10⁻⁴ mol/L |
| 8 | Option 1: 1715 cm⁻¹ | C=O (carbonyl) |

## Formulas used

- **Total hardness** (ppm as CaCO₃) = V(EDTA) × M(EDTA) × 100000 / V(sample), with volumes in mL.
- **CaCO₃ equivalent** = mass of salt × 100 / molecular mass of salt.
- **Lime, Ca(OH)₂** = 0.74 × [Ca(HCO₃)₂ + 2 × Mg(HCO₃)₂ + MgCl₂ + MgSO₄], as CaCO₃ equivalents.
- **Soda, Na₂CO₃** = 1.06 × [CaCl₂ + CaSO₄ + MgCl₂ + MgSO₄], as CaCO₃ equivalents.
- **Viscosity index** = (L − U) / (L − H) × 100. For VI above 100: (10ᴺ − 1) / 0.00715 + 100, where N = (log H − log U) / log Y.
- **Frequency** = c / λ; **wavenumber** (cm⁻¹) = 10⁴ / λ (µm).
- **Beer-Lambert law:** c = A / (ε × l).

## Limitations

- Lime and soda amounts are theoretical, assuming 100 % pure chemicals.
- Viscosity index uses an abridged ASTM D2270 table and needs ν100 of at least 2 cSt.
- Polymer search only covers the built-in list.
- IR ranges are approximate and overlap, so one peak can match several groups.
