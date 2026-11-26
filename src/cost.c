#include <stdio.h>


double boiler_fuel(double heat_kwh, double eta)
{
    return heat_kwh / eta;
}


double oil_litres(double fuel_kwh, double kwh_per_litre)
{
    return fuel_kwh / kwh_per_litre;
}


double oil_price_per_kwh(double p_per_litre, double kwh_per_litre)
{
    return p_per_litre / kwh_per_litre;
}


double energy_cost(double amount, double unit_price)
{
    return amount * unit_price;
}


double breakeven_price(double fuel_p_per_kwh, double spf, double eta)
{
    return fuel_p_per_kwh * spf / eta;
}


double breakeven_spf(double elec_p_per_kwh, double fuel_p_per_kwh, double eta)
{
    return elec_p_per_kwh * eta / fuel_p_per_kwh;
}
