/*
 * main.c - Group 9: Heat Pump or Boiler? A running-cost calculator for a Derry home
 *
 * The program works hour by hour through a typical year in Derry:
 *   weather -> heat the home needs -> heat pump electricity -> boiler fuel
 *   -> yearly costs -> break-even electricity price
 *
 * main.c runs the menu, prints the results and saves a summary. The sums are
 * done by the functions in heat.c (A), heatpump.c (B) and cost.c (C).
 * Units: C and kWh; prices in pence with 5% VAT; yearly costs in pounds (GBP).
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

#define WEATHER_FILE    "data/temp_hourly.csv"
#define HOURS           8760    /* hours in a typical year                  */
#define KWH_PER_LITRE   10.35   /* energy in one litre of kerosene, kWh     */
#define COP_LOW         3.32    /* datasheet COP at -7, 2 and 7 C outdoors, */
#define COP_MID         4.12    /*   with 35 C water flow                   */
#define COP_HIGH        4.99
#define RADIATOR_RATIO  0.82    /* COP with 55 C flow / COP with 35 C flow  */
#define FIELD_SPF_H2    2.94    /* median SPF of 291 real UK homes          */
#define FIELD_SPF_H4    2.80    /* the same, with back-up heater and pumps  */
#define MCS_DEGREE_DAYS 2360.0  /* MCS degree days, BT postcodes, 15.5 C    */
#define HP_OUTPUT_KW    9.91    /* heat pump output at -7 C, kW             */

/* One value for each hour of the year, shared by every function. The spare
 * place lets the program notice a weather file with too many rows.        */
int    date[HOURS + 1];      /* date of the hour, yyyymmdd                    */
double temp[HOURS + 1];      /* outdoor temperature, C                        */
double heat[HOURS + 1];      /* heat the home needs, kWh                      */
double elec35[HOURS + 1];    /* heat pump electricity with 35 C flow, kWh     */
double elec55[HOURS + 1];    /* heat pump electricity with 55 C flow, kWh     */

typedef struct {             /* the six inputs the user can change (Table I)  */
    double H;                /* 1 yearly heat demand, kWh                     */
    double T_bal;            /* 2 base temperature, C                         */
    double eta;              /* 3 boiler efficiency, oil and gas              */
    double p_elec;           /* 4 electricity price, p/kWh                    */
    double p_gas;            /* 5 gas price, p/kWh                            */
    double p_oil;            /* 6 heating oil price, p/litre                  */
} Inputs;

typedef struct {             /* the results for one year. 35 and 55: the model
                                with 35 C or 55 C flow; h2 and h4: the SPF of
                                real UK homes                                 */
    double heat, UA, degree_days;               /* kWh, kW/K, K day           */
    double peak;                                /* largest hourly demand, kW  */
    int    peak_hour;                           /* its hour, 0 to 8759        */
    double fuel_kwh, litres;                    /* fuel a boiler burns        */
    double spf35, spf55;                        /* heat pump SPF (model)      */
    double elec35, elec55, elec_h2, elec_h4;    /* electricity, kWh           */
    double cost_oil, cost_gas, cost35, cost55, cost_h2, cost_h4;    /* GBP    */
    double be_oil35, be_oil55, be_oil_h2, be_oil_h4;  /* break-even electricity */
    double be_gas35, be_gas55, be_gas_h2, be_gas_h4;  /* prices, p/kWh          */
    double spf_tie_oil, spf_tie_gas;            /* SPF needed to tie today    */
} Results;

/* Functions in heat.c, heatpump.c and cost.c */
int    load_temps(char filename[], int date[], double temps[], int max_temps);
double degree_hours(double temps[], int count, double T_bal);
double compute_heat(double temps[], int count, double H, double T_bal, double heat[]);
double cop_at(double T, int radiator_case);
void   compute_elec(double temps[], double heat[], double elec[], int n, int radiator_case);
double sum_array(double values[], int n);
double compute_spf(double heat[], double elec[], int n);
double boiler_fuel(double heat_kwh, double eta);
double oil_litres(double fuel_kwh, double kwh_per_litre);
double oil_price_per_kwh(double p_per_litre, double kwh_per_litre);
double energy_cost(double amount, double unit_price);
double breakeven_price(double fuel_p_per_kwh, double spf, double eta);
double breakeven_spf(double elec_p_per_kwh, double fuel_p_per_kwh, double eta);

/* Functions in this file, written below main */
double  read_number(void);
Inputs  default_inputs(void);
Inputs  set_input(Inputs in, int which, double value);
Inputs  change_input(Inputs in);
void    print_inputs(FILE *fp, Inputs in);
Results run_model(Inputs in);
void    print_results(FILE *fp, Inputs in, Results r);
void    print_hp_row(FILE *fp, char name[], double spf, double elec, double cost, Results r);
void    print_cheapest(FILE *fp, double oil, double gas, double heat_pump);
void    print_line(FILE *fp);
void    run_checks(FILE *fp, Inputs in, Results r);
int     pass_fail(FILE *fp, char name[], int ok);
void    sensitivity(FILE *fp, Inputs in);
void    save_summary(Inputs in, Results r);


int main(void)
{
    Inputs  in = default_inputs();
    Results r;
    int     choice = -1;

    printf("\n  HEAT PUMP OR BOILER?  Running-cost calculator for a Derry home\n");
    if (load_temps(WEATHER_FILE, date, temp, HOURS + 1) != HOURS) {
        printf("  The weather file must hold all %d hours of a typical year.\n", HOURS);
        return 1;
    }

    while (choice != 0) {
        printf("\n  MENU  1 Show the inputs       2 Change an input     3 Results\n");
        printf("        4 Checks C1 to C8       5 Sensitivity study   6 Save summary.txt\n");
        printf("        7 Default inputs        0 Quit\n");
        printf("  Choice: ");
        choice = (int) read_number();
        r = run_model(in);            

        if (choice == 1)      print_inputs(stdout, in);
        else if (choice == 2) in = change_input(in);
        else if (choice == 3) print_results(stdout, in, r);
        else if (choice == 4) run_checks(stdout, in, r);
        else if (choice == 5) sensitivity(stdout, in);
        else if (choice == 6) save_summary(in, r);
        else if (choice == 7) { in = default_inputs(); printf("  Default inputs restored.\n"); }
        else if (choice == 0) printf("  Goodbye.\n");
        else                  printf("  Please type a number from 0 to 7.\n");
    }
    return 0;
}


/* inputs */
/* Reads a number typed by the user. Returns -1 if a word that is not a
 * number was typed (the word is thrown away), and 0 if the input ended.  */
double read_number(void)
{
    double value = -1.0;
    int    status;

    status = scanf("%lf", &value);
    if (status == 0) {
        scanf("%*s");
        value = -1.0;
    }
    if (status == EOF)
        value = 0.0;
    return value;
}


/* The central values of Table I (data/Table_I_Inputs_Group9.xlsx) */
Inputs default_inputs(void)
{
    Inputs in;

    in.H      = 10000.0;    /* NI typical gas use 12,000 kWh x 0.85, rounded */
    in.T_bal  = 15.5;       /* UK degree-day base temperature (CIBSE TM41)   */
    in.eta    = 0.85;       /* boiler field trial (EST): 82.5% and 85.3%     */
    in.p_elec = 34.15;      /* Power NI from 1 Jul 2026                      */
    in.p_gas  = 8.83;       /* firmus energy, Ten Towns, from 1 Oct 2026     */
    in.p_oil  = 98.9;       /* Consumer Council NI average, 900 L, 20 Nov 2026 */
    return in;
}


/* Returns the inputs with input number `which` (1 to 6) set to value.
 * which = 0 changes nothing.                                          */
Inputs set_input(Inputs in, int which, double value)
{
    if (which == 1) in.H      = value;
    if (which == 2) in.T_bal  = value;
    if (which == 3) in.eta    = value;
    if (which == 4) in.p_elec = value;
    if (which == 5) in.p_gas  = value;
    if (which == 6) in.p_oil  = value;
    return in;
}


/* Asks which input to change and its new value. The allowed ranges are
 * wider than Table I, so other cases can be tried. Place 0 is not used. */
Inputs change_input(Inputs in)
{
    double low[7]  = {0.0,    500.0,  5.0, 0.5,   1.0,   1.0,  10.0};
    double high[7] = {0.0, 100000.0, 25.0, 1.0, 200.0, 100.0, 500.0};
    double value;
    int    which;

    print_inputs(stdout, in);
    printf("  Which input do you want to change (1 to 6)? ");
    which = (int) read_number();
    if (which < 1 || which > 6) {
        printf("  No input changed.\n");
        return in;
    }

    printf("  New value (%g to %g): ", low[which], high[which]);
    value = read_number();
    if (value < low[which] || value > high[which]) {
        printf("  That is not a number from %g to %g. No input changed.\n",
               low[which], high[which]);
        return in;
    }
    printf("  Input %d is now %g. Choose 3 to see the new results.\n", which, value);
    return set_input(in, which, value);
}


/* Every print function takes a file pointer fp: stdout prints on the screen,
 * the pointer of results/summary.txt prints the same text into that file. */
void print_inputs(FILE *fp, Inputs in)
{
    fprintf(fp, "\n  INPUTS                                         (Table I low to high)\n");
    print_line(fp);
    fprintf(fp, "   1  Yearly heat demand H         %9.2f kWh      (7000 to 14000)\n", in.H);
    fprintf(fp, "   2  Base temperature T_bal       %9.2f C        (13.5 to 17.5)\n", in.T_bal);
    fprintf(fp, "   3  Boiler efficiency, oil & gas %9.2f          (0.80 to 0.90)\n", in.eta);
    fprintf(fp, "   4  Electricity price            %9.2f p/kWh    (20 to 50)\n", in.p_elec);
    fprintf(fp, "   5  Gas price                    %9.2f p/kWh    (7 to 10)\n", in.p_gas);
    fprintf(fp, "   6  Heating oil price            %9.2f p/litre  (68 to 125)\n", in.p_oil);
    fprintf(fp, "  Fixed: weather %s (PVGIS typical year, Derry);\n", WEATHER_FILE);
    fprintf(fp, "         kerosene %.2f kWh/litre; heat pump COP %.2f / %.2f / %.2f at\n",
            KWH_PER_LITRE, COP_LOW, COP_MID, COP_HIGH);
    fprintf(fp, "         -7 / 2 / 7 C outdoors with 35 C flow, and x %.2f with 55 C flow.\n",
            RADIATOR_RATIO);
}


/* the model */
/* Works out the whole year for one set of inputs: fills the hourly arrays
 * heat, elec35 and elec55 and returns the results for the year.          */
Results run_model(Inputs in)
{
    Results r;
    int     i;
    double  oil_p = oil_price_per_kwh(in.p_oil, KWH_PER_LITRE);   /* p/kWh */

    /* 1. heat the home needs in every hour, and the peak hour (heat.c) */
    r.UA          = compute_heat(temp, HOURS, in.H, in.T_bal, heat);
    r.heat        = sum_array(heat, HOURS);
    r.degree_days = degree_hours(temp, HOURS, in.T_bal) / 24.0;
    r.peak_hour   = 0;
    for (i = 1; i < HOURS; i++) {
        if (heat[i] > heat[r.peak_hour])
            r.peak_hour = i;
    }
    r.peak = heat[r.peak_hour];             /* kWh in one hour = kW */

    /* 2. heat pump electricity (heatpump.c) */
    compute_elec(temp, heat, elec35, HOURS, 0);     /* 35 C flow: underfloor */
    compute_elec(temp, heat, elec55, HOURS, 1);     /* 55 C flow: radiators  */
    r.elec35  = sum_array(elec35, HOURS);
    r.elec55  = sum_array(elec55, HOURS);
    r.spf35   = compute_spf(heat, elec35, HOURS);
    r.spf55   = compute_spf(heat, elec55, HOURS);
    r.elec_h2 = r.heat / FIELD_SPF_H2;
    r.elec_h4 = r.heat / FIELD_SPF_H4;

    /* 3. boiler fuel, and 4. yearly costs: cost.c gives pence, / 100 for GBP */
    r.fuel_kwh = boiler_fuel(r.heat, in.eta);
    r.litres   = oil_litres(r.fuel_kwh, KWH_PER_LITRE);
    r.cost_oil = energy_cost(r.litres,   in.p_oil)  / 100.0;
    r.cost_gas = energy_cost(r.fuel_kwh, in.p_gas)  / 100.0;
    r.cost35   = energy_cost(r.elec35,   in.p_elec) / 100.0;
    r.cost55   = energy_cost(r.elec55,   in.p_elec) / 100.0;
    r.cost_h2  = energy_cost(r.elec_h2,  in.p_elec) / 100.0;
    r.cost_h4  = energy_cost(r.elec_h4,  in.p_elec) / 100.0;

    /* 5. break-even electricity prices, p/kWh (cost.c) */
    r.be_oil35    = breakeven_price(oil_p, r.spf35, in.eta);
    r.be_oil55    = breakeven_price(oil_p, r.spf55, in.eta);
    r.be_oil_h2   = breakeven_price(oil_p, FIELD_SPF_H2, in.eta);
    r.be_oil_h4   = breakeven_price(oil_p, FIELD_SPF_H4, in.eta);
    r.be_gas35    = breakeven_price(in.p_gas, r.spf35, in.eta);
    r.be_gas55    = breakeven_price(in.p_gas, r.spf55, in.eta);
    r.be_gas_h2   = breakeven_price(in.p_gas, FIELD_SPF_H2, in.eta);
    r.be_gas_h4   = breakeven_price(in.p_gas, FIELD_SPF_H4, in.eta);
    r.spf_tie_oil = breakeven_spf(in.p_elec, oil_p, in.eta);
    r.spf_tie_gas = breakeven_spf(in.p_elec, in.p_gas, in.eta);
    return r;
}


/* results */
void print_results(FILE *fp, Inputs in, Results r)
{
    int d = date[r.peak_hour];      /* yyyymmdd: d % 100 is the day, (d / 100) % 100 the month */

    fprintf(fp, "\n  RESULTS FOR ONE TYPICAL YEAR\n");
    print_line(fp);
    fprintf(fp, "  Weather      %d hours; mean outdoor temperature %.2f C\n",
            HOURS, sum_array(temp, HOURS) / HOURS);
    fprintf(fp, "  Heat demand  %.0f kWh; %.1f degree days below %.1f C; UA %.4f kW/K\n",
            r.heat, r.degree_days, in.T_bal, r.UA);
    fprintf(fp, "               peak %.2f kW at %02d:00 on %02d/%02d (%.2f C)\n",
            r.peak, r.peak_hour % 24, d % 100, (d / 100) % 100, temp[r.peak_hour]);

    fprintf(fp, "\n  Boiler (efficiency %.2f)        Fuel bought            Cost per year\n", in.eta);
    fprintf(fp, "  Oil boiler                    %8.1f litres          GBP %8.2f\n", r.litres, r.cost_oil);
    fprintf(fp, "  Gas boiler                    %8.1f kWh             GBP %8.2f\n", r.fuel_kwh, r.cost_gas);

    fprintf(fp, "\n  Heat pump                      SPF  Electricity  Cost per    Saving per year\n");
    fprintf(fp, "                                        (kWh)     year (GBP)  vs oil   vs gas\n");
    print_hp_row(fp, "35 C flow, datasheet COP",    r.spf35,      r.elec35,  r.cost35,  r);
    print_hp_row(fp, "55 C flow, datasheet x 0.82", r.spf55,      r.elec55,  r.cost55,  r);
    print_hp_row(fp, "Real UK homes, median H2",    FIELD_SPF_H2, r.elec_h2, r.cost_h2, r);
    print_hp_row(fp, "Real UK homes, median H4",    FIELD_SPF_H4, r.elec_h4, r.cost_h4, r);
    fprintf(fp, "  (a negative saving means the heat pump costs more)\n");

    fprintf(fp, "\n  Break-even electricity price: the heat pump costs the same as the\n");
    fprintf(fp, "  boiler when electricity costs this much (today %.2f p/kWh)\n", in.p_elec);
    fprintf(fp, "                                  against oil   against gas\n");
    fprintf(fp, "  35 C flow, datasheet COP         %6.2f p      %6.2f p\n", r.be_oil35, r.be_gas35);
    fprintf(fp, "  55 C flow, datasheet x 0.82      %6.2f p      %6.2f p\n", r.be_oil55, r.be_gas55);
    fprintf(fp, "  Real UK homes, median H2         %6.2f p      %6.2f p\n", r.be_oil_h2, r.be_gas_h2);
    fprintf(fp, "  Real UK homes, median H4         %6.2f p      %6.2f p\n", r.be_oil_h4, r.be_gas_h4);
    fprintf(fp, "  SPF the heat pump needs to match today's prices: %.2f against oil,\n", r.spf_tie_oil);
    fprintf(fp, "  %.2f against gas (real UK homes: %.2f H2, %.2f H4).\n",
            r.spf_tie_gas, FIELD_SPF_H2, FIELD_SPF_H4);

    fprintf(fp, "\n  Cheapest with the datasheet COP (35 C flow):  ");
    print_cheapest(fp, r.cost_oil, r.cost_gas, r.cost35);
    fprintf(fp, "\n  Cheapest with the SPF of real UK homes (H2):  ");
    print_cheapest(fp, r.cost_oil, r.cost_gas, r.cost_h2);
    fprintf(fp, "\n");
}


/* One row of the heat pump table: SPF, electricity, cost and the savings */
void print_hp_row(FILE *fp, char name[], double spf, double elec, double cost, Results r)
{
    fprintf(fp, "  %-30s %4.2f  %8.1f    %8.2f  %7.2f  %7.2f\n",
            name, spf, elec, cost, r.cost_oil - cost, r.cost_gas - cost);
}


/* Prints which of the three yearly costs is the smallest */
void print_cheapest(FILE *fp, double oil, double gas, double heat_pump)
{
    if (heat_pump < oil && heat_pump < gas)
        fprintf(fp, "heat pump");
    else if (gas < oil)
        fprintf(fp, "gas      ");
    else
        fprintf(fp, "oil      ");
}


void print_line(FILE *fp)
{
    fprintf(fp, "  ------------------------------------------------------------------------\n");
}


/* the checks */
/* Checks C1 to C8 (Table II). C4 is done in MATLAB and C8 is information
 * for the Discussion, so six of them give PASS or FAIL.                  */
void run_checks(FILE *fp, Inputs in, Results r)
{
    int    i, day, first = 0, ok, fails = 0, negative = 0;
    double T, gap, mean, dd, q_hand, e_hand;
    double worst = 0.0, coldest = 100.0, warmest = -100.0, q_day = 0.0, e_day = 0.0;

    fprintf(fp, "\n  CHECKS (Table II)\n");
    print_line(fp);

    /* C1: the COP curve goes through the datasheet points, is 0.82 times lower
     * with 55 C flow, and never falls as the outdoor air gets warmer.        */
    ok = 1;
    if (fabs(cop_at(-7.0, 0) - COP_LOW) > 1e-9 || fabs(cop_at(2.0, 0) - COP_MID) > 1e-9 ||
        fabs(cop_at(7.0, 0) - COP_HIGH) > 1e-9 ||
        fabs(cop_at(2.0, 1) - RADIATOR_RATIO * COP_MID) > 1e-9)
        ok = 0;
    for (T = -15.0; T < 20.0; T = T + 0.5) {
        if (cop_at(T + 0.5, 0) < cop_at(T, 0))
            ok = 0;
    }
    fails = fails + pass_fail(fp, "C1  Datasheet match", ok);
    fprintf(fp, "      COP %.2f / %.2f / %.2f at -7 / 2 / 7 C (datasheet %.2f / %.2f / %.2f)\n",
            cop_at(-7.0, 0), cop_at(2.0, 0), cop_at(7.0, 0), COP_LOW, COP_MID, COP_HIGH);

    /* C2: energy balance. The hours add up to H, no hour is negative, and
     * electricity x COP = heat in every hour.                             */
    for (i = 0; i < HOURS; i++) {
        gap = fabs(elec35[i] * cop_at(temp[i], 0) - heat[i]);
        if (gap > worst) worst = gap;
        gap = fabs(elec55[i] * cop_at(temp[i], 1) - heat[i]);
        if (gap > worst) worst = gap;
        if (heat[i] < 0.0) negative = negative + 1;
    }
    ok = 1;
    if (fabs(r.heat - in.H) > 1e-6 * in.H || worst > 1e-9 || negative > 0)
        ok = 0;
    fails = fails + pass_fail(fp, "C2  Energy balance", ok);
    fprintf(fp, "      hours add up to %.4f kWh (H = %.0f); %d hours below zero;\n",
            r.heat, in.H, negative);
    fprintf(fp, "      largest |e x COP - q| in any hour %.1e kWh\n", worst);

    /* C3: hand calculation of the coldest day. When every hour of the day is
     * below T_bal, its heat is exactly UA x 24 x (T_bal - daily mean), and its
     * electricity is close to that heat / COP(daily mean).                  */
    for (day = 0; day < HOURS / 24; day++) {
        mean = 0.0;
        for (i = 24 * day; i < 24 * day + 24; i++)
            mean = mean + temp[i];
        mean = mean / 24.0;
        if (mean < coldest) {
            coldest = mean;
            first   = 24 * day;             /* first hour of the coldest day */
        }
    }
    for (i = first; i < first + 24; i++) {
        q_day = q_day + heat[i];
        e_day = e_day + elec35[i];
        if (temp[i] > warmest) warmest = temp[i];
    }
    q_hand = r.UA * 24.0 * (in.T_bal - coldest);
    e_hand = q_hand / cop_at(coldest, 0);
    ok = 1;
    if (warmest >= in.T_bal || fabs(q_day - q_hand) > 0.001 * q_hand ||
        fabs(e_day - e_hand) > 0.02 * e_hand)
        ok = 0;
    fails = fails + pass_fail(fp, "C3  Hand calculation", ok);
    fprintf(fp, "      coldest day %02d/%02d, mean %.2f C: UA x 24 x (%.1f - (%.2f)) = %.2f kWh\n",
            date[first] % 100, (date[first] / 100) % 100, coldest, in.T_bal, coldest, q_hand);
    fprintf(fp, "      program %.2f kWh heat, %.2f kWh electricity; by hand %.2f and %.2f\n",
            q_day, e_day, q_hand, e_hand);

    /* C4: independent twin, done once in MATLAB (matlab/twin_check.m) */
    fprintf(fp, "  %-34s MATLAB\n", "C4  Independent twin");
    fprintf(fp, "      matlab/twin_check.m redid the year from the final results/*.dat files\n");

    /* C5: the SPF is between the lowest and highest datasheet COP, and at the
     * break-even price the heat pump costs the same as each boiler.        */
    gap = fabs(energy_cost(r.elec35, r.be_oil35) / 100.0 - r.cost_oil) +
          fabs(energy_cost(r.elec35, r.be_gas35) / 100.0 - r.cost_gas);     /* GBP */
    ok = 1;
    if (r.spf35 < COP_LOW || r.spf35 > COP_HIGH || gap > 0.01)
        ok = 0;
    fails = fails + pass_fail(fp, "C5  Bounds and break-even", ok);
    fprintf(fp, "      SPF %.3f is between %.2f and %.2f; at the break-even price the\n",
            r.spf35, COP_LOW, COP_HIGH);
    fprintf(fp, "      heat pump and boiler costs differ by %.1e p (must be under 1 p)\n", 100.0 * gap);

    /* C6: degree days of the weather file (base 15.5 C) within 15% of MCS */
    dd  = degree_hours(temp, HOURS, 15.5) / 24.0;
    gap = (dd - MCS_DEGREE_DAYS) / MCS_DEGREE_DAYS;
    fails = fails + pass_fail(fp, "C6  Climate plausibility", fabs(gap) <= 0.15);
    fprintf(fp, "      %.1f degree days at base 15.5 C, %+.1f%% from MCS %.0f (limit 15%%)\n",
            dd, 100.0 * gap, MCS_DEGREE_DAYS);

    /* C7: the heat pump can meet the coldest hour of the year */
    fails = fails + pass_fail(fp, "C7  Capacity", r.peak < HP_OUTPUT_KW);
    fprintf(fp, "      peak demand %.2f kW at %.2f C; the heat pump gives %.2f kW at -7 C\n",
            r.peak, temp[r.peak_hour], HP_OUTPUT_KW);

    /* C8: the model's SPF against real UK homes (for the Discussion) */
    fprintf(fp, "  %-34s INFO\n", "C8  Field comparison");
    fprintf(fp, "      model SPF %.2f (35 C) and %.2f (55 C); real UK homes %.2f (H2), %.2f (H4)\n",
            r.spf35, r.spf55, FIELD_SPF_H2, FIELD_SPF_H4);
    fprintf(fp, "      the model is %.0f%% above H2: lab COPs, no on/off cycling, pumps or hot water\n",
            100.0 * (r.spf35 / FIELD_SPF_H2 - 1.0));

    fprintf(fp, "\n  %d of the 6 PASS/FAIL checks failed.\n", fails);
}


/* Prints the name of a check and PASS (ok = 1) or FAIL (ok = 0). A test such
 * as  r.peak < HP_OUTPUT_KW  is 1 when true and 0 when false, so it can be
 * passed straight in as ok.
 * Returns 1 for a FAIL, so the fails can be counted.            */
int pass_fail(FILE *fp, char name[], int ok)
{
    if (ok == 1) {
        fprintf(fp, "  %-34s PASS\n", name);
        return 0;
    }
    fprintf(fp, "  %-34s FAIL\n", name);
    return 1;
}


/* sensitivity study */
/* Each input in turn at its Table I low and high value, the others as they
 * are now. Row 0 (which = 0) is the inputs as set now.                    */
void sensitivity(FILE *fp, Inputs in)
{
    char    names[7][22] = {"Inputs as set now", "Heat demand (kWh)", "Base temperature (C)",
                            "Boiler efficiency", "Electricity (p/kWh)", "Gas (p/kWh)",
                            "Oil (p/litre)"};
    int     which[13] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6};    /* input changed */
    double  value[13] = {0, 7000, 14000, 13.5, 17.5, 0.80, 0.90,     /* low, high     */
                         20, 50, 7, 10, 68, 125};
    int     row;
    Results r;

    fprintf(fp, "\n  SENSITIVITY STUDY: one input at a time at its Table I low and high value\n");
    print_line(fp);
    fprintf(fp, "                                    Cost per year (GBP)             Cheapest with\n");
    fprintf(fp, "  Input changed           Value     Oil    Gas  HP 35C  HP real    model SPF  real SPF\n");

    for (row = 0; row < 13; row++) {
        r = run_model(set_input(in, which[row], value[row]));
        if (row == 0)
            fprintf(fp, "  %-20s %8s", names[0], "-");
        else
            fprintf(fp, "  %-20s %8.2f", names[which[row]], value[row]);
        fprintf(fp, "  %6.0f %6.0f  %6.0f  %6.0f    ", r.cost_oil, r.cost_gas, r.cost35, r.cost_h2);
        print_cheapest(fp, r.cost_oil, r.cost_gas, r.cost35);
        fprintf(fp, "  ");
        print_cheapest(fp, r.cost_oil, r.cost_gas, r.cost_h2);
        fprintf(fp, "\n");
    }
    fprintf(fp, "  HP 35C: datasheet COP, 35 C flow. HP real: SPF %.2f of real UK homes (H2).\n",
            FIELD_SPF_H2);
}


/* result file */
/* results/summary.txt holds the same text as menu options 1, 3, 4 and 5.
 * (The .dat files MATLAB used for the figures and check C4 were made once,
 * with the final Table I inputs, on 26 Nov 2026.)                         */
void save_summary(Inputs in, Results r)
{
    FILE *fp = fopen("results/summary.txt", "w");

    if (fp == NULL) {
        printf("  Error: cannot write results/summary.txt. Start the program from the\n"
               "  project folder and close the file if another program has it open.\n");
        return;
    }
    fprintf(fp, "  HEAT PUMP OR BOILER? A Running-Cost Calculator for a Derry Home\n");
    fprintf(fp, "  Group 9, EEE131. Written by the program (menu option 6).\n");
    print_inputs(fp, in);
    print_results(fp, in, r);
    run_checks(fp, in, r);
    sensitivity(fp, in);
    fclose(fp);
    printf("  Saved: results/summary.txt\n");
}
