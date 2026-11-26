#define _CRT_SECURE_NO_WARNINGS  
#include <stdio.h>

int load_temps(char filename[], int date[], double temps[], int max_temps)
{
    FILE  *file;
    int    count = 0, items, day, time, ok = 1;
    double temperature;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("  Error: cannot open the weather file %s.\n", filename);
        printf("  Start the program from the project folder (the one that holds\n");
        printf("  the data, src and results folders).\n");
        return -1;
    }

    items = fscanf(file, "%*[^\n]");  

  
    items = fscanf(file, "%d%*c%d%*c%lf%*[^\n]", &day, &time, &temperature);
    while (items == 3 && count < max_temps && ok == 1) {
        if (time != (count % 24) * 100) {       
            printf("  Error: line %d of %s has the time %04d; expected %04d\n",
                   count + 2, filename, time, (count % 24) * 100);
            ok = 0;
        }
        else if (temperature < -50.0 || temperature > 50.0) {
            printf("  Error: line %d of %s has the temperature %.2f C\n",
                   count + 2, filename, temperature);
            ok = 0;
        }
        else {
            date[count]  = day;
            temps[count] = temperature;
            count++;
            items = fscanf(file, "%d%*c%d%*c%lf%*[^\n]", &day, &time, &temperature);
        }
    }
    fclose(file);

    if (ok == 0)
        count = -1;
    return count;
}


double degree_hours(double temps[], int count, double T_bal)
{
    int    i;
    double total = 0.0;

    for (i = 0; i < count; i++) {
        if (temps[i] < T_bal)
            total += T_bal - temps[i];
    }
    return total;
}

                                                
double compute_heat(double temps[], int count, double H, double T_bal, double heat[])
{
    int    i;
    double UA = 0.0, dh;

    dh = degree_hours(temps, count, T_bal);
    if (dh > 0.0)
        UA = H / dh;

    for (i = 0; i < count; i++) {
        heat[i] = UA * (T_bal - temps[i]);
        if (heat[i] < 0.0)
            heat[i] = 0.0;          
    }
    return UA;
}
