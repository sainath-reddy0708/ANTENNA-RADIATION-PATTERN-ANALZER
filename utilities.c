
#include <stdio.h>
#include <math.h>
#include "project.h"

double degrees_to_radians(double degrees)
{
    return degrees * PI / 180.0;
}

double power_to_db(double power)
{
    if (power <= 0.0)
        return DB_FLOOR;

    return 10.0 * log10(power);
}

int validate_config(const AnalyzerConfig *config)
{
    if (config == NULL)
        return 0;

    if (config->type != HALF_WAVE_DIPOLE &&
        config->type != SHORT_DIPOLE)
        return 0;

    if (config->start_angle < 0.0 ||
        config->end_angle > 180.0 ||
        config->start_angle >= config->end_angle)
        return 0;

    if (config->step_angle <= 0.0 ||
        config->step_angle > 30.0)
        return 0;

    double count =
        (config->end_angle - config->start_angle)
        / config->step_angle;

    if (count > MAX_SAMPLES - 1)
        return 0;

    return 1;
}

void display_results(const PatternResult *result)
{
    if (result == NULL || result->count == 0)
        return;

    printf("\n========================================\n");
    printf(" ANTENNA RADIATION PATTERN ANALYZER\n");
    printf("========================================\n");

    printf("\n%-15s %-18s %-15s\n",
           "Angle (deg)",
           "Normalized Power",
           "Power (dB)");

    printf("-----------------------------------------------\n");

    for (int i = 0; i < result->count; i++)
    {
        printf("%-15.2f %-18.6f %-15.2f\n",
               result->samples[i].angle,
               result->samples[i].power,
               result->samples[i].power_db);
    }

    printf("-----------------------------------------------\n");

    printf("\nMaximum Radiation Power : %.6f\n",
           result->max_power);

    printf("Maximum Radiation Angle : %.2f degrees\n",
           result->max_angle);

    printf("Half Power Beamwidth    : %.2f degrees\n",
           result->hpbw);

    printf("\nAnalysis completed successfully.\n");
}
