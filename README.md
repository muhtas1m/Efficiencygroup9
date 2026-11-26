# Heat Pump or Boiler? A Running-Cost Calculator for a Derry Home

**Group 9:** Muhtasim Alam, Megan Brown, Alfie F Doherty, Grainne Cassidy
**Module:** EEE131 Programming for Engineering, Ulster University, 2026–27
**Status:** final (inputs frozen and figures made, 26 Nov 2026)

A C program works hour by hour through a typical year of outdoor temperatures for
Derry~Londonderry. It finds the heat a reference home needs, the electricity an
air-source heat pump would use, and the fuel an oil or gas boiler would burn. It then
compares the yearly running costs, finds the electricity price at which the heat pump
and each boiler cost the same, and checks its own results. MATLAB draws the figures and
recalculates the year independently (check C4).

**Main finding:** with the datasheet performance the heat pump is the cheapest system
(£743 a year against £1,124 for oil and £1,039 for gas). With the performance measured
in real UK homes it costs more than either boiler. It needs a seasonal performance
factor (SPF) of 3.04 to beat oil and 3.29 to beat gas at November 2026 prices.

## 1. Build and run

You need a C compiler (gcc). Open a command prompt in this folder (the one that holds
`src`, `data` and `results`):

```
gcc -Wall -std=c99 -o calc src/main.c src/heat.c src/heatpump.c src/cost.c -lm
calc
```

On Windows you can double-click `build.bat` instead (it needs MinGW-w64 gcc).
In Visual Studio, add the four `.c` files from `src` to one project, build it, and set
Project > Properties > Debugging > Working Directory to this folder. The program must
start in this folder, because it reads `data/temp_hourly.csv` and writes to `results/`.

```
MENU  1 Show the inputs       2 Change an input     3 Results
      4 Checks C1 to C8       5 Sensitivity study   6 Save summary.txt
      7 Default inputs        0 Quit
```

Option 2 changes one of the six inputs (heat demand, base temperature, boiler
efficiency, electricity, gas or oil price); option 5 sets each input in turn to its
Table I low and high value.

## 2. How the program works

```
data/temp_hourly.csv ──► heat.c ──────────► heatpump.c ──────► cost.c ─────────► main.c
 8,760 hourly T          q = UA·(T_bal − T)   e = q / COP(T)    fuel = H / η       menu, checks,
 (PVGIS, Derry)          UA = H / Σ(T_bal − T) SPF = Σq / Σe    costs, break-even  sensitivity,
                                                                                  summary.txt
```

| File | Role | What it does |
|---|---|---|
| `src/heat.c` | A | reads the weather file (checks every hour), degree-hours, hourly heat demand |
| `src/heatpump.c` | B | COP curve through the three datasheet points, electricity per hour, SPF |
| `src/cost.c` | C | boiler fuel, oil litres, costs, break-even electricity price, SPF needed to tie |
| `src/main.c` | D | menu, the model run, checks C1–C8, sensitivity study, `summary.txt` |

The break-even electricity price is p_e = p_fuel × SPF / η. The size of the home (H)
cancels, so it holds for any home.

## 3. Inputs (Table I, final)

All prices include 5% VAT; fuel energy is gross. Sources and checks are in
`data/Table_I_Inputs_Group9.xlsx`.

| Input | Central value | Low to high | Source |
|---|---|---|---|
| Hourly outdoor temperature | 8,760 values | | PVGIS typical meteorological year, Derry |
| Yearly heat demand H | 10,000 kWh | 7,000–14,000 | Utility Regulator: typical NI gas use 12,000 kWh × 0.85 |
| Base temperature T_bal | 15.5 °C | 13.5–17.5 | CIBSE TM41 |
| Boiler efficiency η (oil and gas) | 0.85 | 0.80–0.90 | Energy Saving Trust boiler field trial |
| Electricity | 34.15 p/kWh | 20–50 | Power NI, from 1 Jul 2026 |
| Gas | 8.83 p/kWh | 7–10 | firmus energy Ten Towns, from 1 Oct 2026 |
| Heating oil | 98.9 p/litre | 68–125 | Consumer Council NI, 900 L average, 20 Nov 2026 |
| Kerosene energy | 10.35 kWh/litre | | Which?; cross-checked from density and calorific value |
| Heat pump COP, 35 °C flow | 3.32 / 4.12 / 4.99 at −7 / 2 / 7 °C | | Stiebel Eltron WPL 19 A datasheet (EN 14511) |
| 55 °C flow (radiators) | COP × 0.82 | | datasheet SCOP 3.64 / 4.44 |
| SPF of real UK homes | 2.94 (H2), 2.80 (H4) | | Energy Systems Catapult, Electrification of Heat trial |

## 4. Results with the default inputs

| | SPF / efficiency | Energy bought | Cost per year |
|---|---|---|---|
| Oil boiler | 0.85 | 1,136.7 litres | £1,124.18 |
| Gas boiler | 0.85 | 11,764.7 kWh | £1,038.82 |
| Heat pump, 35 °C flow (datasheet) | 4.60 | 2,175.2 kWh | £742.84 |
| Heat pump, 55 °C flow (radiators) | 3.77 | 2,652.7 kWh | £905.91 |
| Heat pump, real UK homes (H2) | 2.94 | 3,401.4 kWh | £1,161.56 |
| Heat pump, real UK homes (H4) | 2.80 | 3,571.4 kWh | £1,219.64 |

Break-even electricity price (today 34.15 p/kWh): against oil 51.68 p (35 °C flow),
42.38 p (55 °C), 33.05 p (H2), 31.48 p (H4); against gas 47.76 p, 39.16 p, 30.54 p,
29.09 p. SPF needed to tie at today's prices: 3.04 against oil, 3.29 against gas.

| Figure | |
|---|---|
| ![Fig. 1](matlab/fig1_cop.png) | **Fig. 1.** COP against outdoor temperature, with the datasheet points and the coldest hour in Derry (−3.65 °C). |
| ![Fig. 2](matlab/fig2_costs.png) | **Fig. 2.** Yearly running cost of each system. HP 35 and HP 55 use the model SPF; HP H2 and HP H4 the SPF of real UK homes. |
| ![Fig. 3](matlab/fig3_breakeven.png) | **Fig. 3.** Break-even electricity price against the oil price. Below a line, the heat pump is cheaper than an oil boiler; the dot is November 2026 prices. |

`matlab/fig4_monthly.png` (heat demand month by month) is for the slides.

## 5. Checks (Table II)

| Check | What it tests | Result |
|---|---|---|
| C1 Datasheet match | COP equals the datasheet at −7, 2 and 7 °C, rises with temperature; 55 °C case = 0.82 × 35 °C | PASS |
| C2 Energy balance | hourly heat adds up to H; no negative hour; e × COP = q every hour | PASS |
| C3 Hand calculation | coldest day (28 Feb, mean −1.73 °C) worked out by hand | PASS (71.23 kWh both ways) |
| C4 Independent twin | `matlab/twin_check.m` recalculates the year and compares 18 numbers | PASS (in MATLAB) |
| C5 Bounds and break-even | SPF between the lowest and highest COP; costs equal at the break-even price | PASS |
| C6 Climate plausibility | degree days within 15% of MCS for BT postcodes (2,360) | PASS (2,418.6, +2.5%) |
| C7 Capacity | peak demand below the heat pump's output at −7 °C (9.91 kW) | PASS (3.30 kW) |
| C8 Field comparison | model SPF against real UK homes | INFO (model 56% higher) |

## 6. Result files

Menu option 6 writes `results/summary.txt`: everything the screen shows (inputs,
results, checks and sensitivity study).

The `.dat` files were written once, on 26 Nov 2026, with the final inputs. The code that
wrote them has since been removed from `main.c` to keep it short, so they are kept here
as the data behind the figures and check C4. Lines starting with `%` are comments, which
MATLAB's `load` skips.

| File | Columns | Used by |
|---|---|---|
| `inputs.dat` | H, T_bal, η, p_elec, p_gas, p_oil, kWh per litre | C4, Fig. 3 |
| `hourly.dat` | month, day, hour, T, q, e35, e55 (8,760 rows) | C4, Fig. 1 |
| `annual.dat` | 18 headline numbers: heat, UA, degree days, peak, SPFs, energy, costs, break-even prices | C4 |
| `cop_curve.dat` | T, COP at 35 °C flow, COP at 55 °C flow (−15 to 20 °C) | Fig. 1 |
| `costs.dat` | system (1 oil, 2 gas, 3 HP 35 °C, 4 HP 55 °C, 5 H2, 6 H4), cost £, energy, η or SPF | Fig. 2 |
| `breakeven.dat` | oil price 50–140 p/litre, break-even electricity price for 35 °C, 55 °C, H2, H4 | Fig. 3 |
| `monthly.dat` | month, hours, mean T, heat, e35, e55 | Fig. 4 |

## 7. MATLAB: figures and check C4

Open MATLAB, set the `matlab` folder as the Current Folder and type `make_all` in the
Command Window, or type one script's name (for example `fig1_cop`). Type the name rather
than saving from the figure window: the scripts save each report figure 8.8 cm wide at
300 dpi, the width of one IEEE column.

| Script | Owner | Makes |
|---|---|---|
| `twin_check.m` | D | check C4: recalculates the year, compares 18 numbers, prints PASS or FAIL |
| `fig1_cop.m` | B | `fig1_cop.png` |
| `fig2_costs.m` | C | `fig2_costs.png` |
| `fig3_breakeven.m` | C | `fig3_breakeven.png` |
| `fig4_monthly.m` | A | `fig4_monthly.png` (slides) |
| `make_all.m` | all | runs all five |

The scripts also run in Octave, the free MATLAB-compatible program.

## 8. Folder map

| Folder / file | Contents |
|---|---|
| `src/` | the four C files |
| `data/temp_hourly.csv` | PVGIS 5.3 typical meteorological year for Derry (8,760 hours) |
| `data/Table_I_Inputs_Group9.xlsx` | Table I: every input with its source, date checked, low and high values |
| `results/` | `summary.txt` and the seven `.dat` files |
| `matlab/` | MATLAB scripts and the four PNG figures |
| `build.bat` | builds and starts the program on Windows |
| `group9-team-plan.html` | the team plan: roles, deadlines and checks |

## 9. Units

Temperatures in °C. Hourly energy in kWh (1 kWh in one hour = 1 kW). Electricity and
gas in pence per kWh and heating oil in pence per litre, all including 5% VAT. Fuel
energy is gross. Costs are worked out in pence and printed in pounds.

## 10. Data sources

Weather: European Commission Joint Research Centre, PVGIS typical meteorological year
tool. Heat pump data: Stiebel Eltron WPL 19 A Set technical datasheet. Field SPF: Energy
Systems Catapult, Electrification of Heat Demonstration Project. Prices: Utility
Regulator (Power NI, firmus energy) and the Consumer Council for Northern Ireland. Full
references with links are in `data/Table_I_Inputs_Group9.xlsx` and the reports.
