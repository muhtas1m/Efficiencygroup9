
#include <stdio.h>

#define T_LOW     (-7.0)   
#define T_MID       2.0
#define T_HIGH      7.0
#define COP_LOW     3.32   
#define COP_MID     4.12    
#define COP_HIGH    4.99    
#define RADIATOR    0.82    


double cop_at(double T, int radiator_case)
{
    double cop;

    if (T <= T_LOW)
        cop = COP_LOW;
    else if (T <= T_MID)
        cop = COP_LOW + (T - T_LOW) / (T_MID - T_LOW) * (COP_MID - COP_LOW);
    else if (T < T_HIGH)
        cop = COP_MID + (T - T_MID) / (T_HIGH - T_MID) * (COP_HIGH - COP_MID);
    else
        cop = COP_HIGH;

    if (radiator_case == 1)
        cop = cop * RADIATOR;
    return cop;
}


void compute_elec(double temps[], double heat[], double elec[], int n, int radiator_case)
{
    int i;

    for (i = 0; i < n; i++)
        elec[i] = heat[i] / cop_at(temps[i], radiator_case);
}


double sum_array(double values[], int n)
{
    int    i;
    double total = 0.0;

    for (i = 0; i < n; i++)
        total += values[i];
    return total;
}


double compute_spf(double heat[], double elec[], int n)
{
    double total_heat, total_elec, spf = 0.0;

    total_heat = sum_array(heat, n);
    total_elec = sum_array(elec, n);
    if (total_elec > 0.0)
        spf = total_heat / total_elec;
    return spf;
}
