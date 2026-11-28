
#include <math.h>
#include "project.h"

double calculate_radiation_power(
    AntennaType type,
    double angle)
{
    double theta = degrees_to_radians(angle);
    double field = 0.0;

    if (type == SHORT_DIPOLE)
    {
        field = sin(theta);
    }
    else if (type == HALF_WAVE_DIPOLE)
    {
        double denominator = sin(theta);

        if (fabs(denominator) < 1e-10)
            return 0.0;

        field = cos((PI / 2.0) * cos(theta))
                / denominator;
    }
    else
    {
        return 0.0;
    }

    return field * field;
}

int analyze_pattern(
    const AnalyzerConfig *config,
    PatternResult *result)
{
    if (!validate_config(config) || result == NULL)
        return 0;

    result->count = 0;
    result->max_power = 0.0;
    result->max_angle = 0.0;
    result->hpbw = 0.0;

    double max_field = 0.0;

    for (int i = 0; i < MAX_SAMPLES; i++)
    {
        double angle = config->start_angle
                       + i * config->step_angle;

        if (angle > config->end_angle + 1e-9)
            break;

        double power = calculate_radiation_power(
            config->type, angle);

        PatternSample *sample =
            &result->samples[result->count];

        sample->angle = angle;
        sample->power = power;
        sample->power_db = power_to_db(power);

        result->count++;

        if (power > max_field)
        {
            max_field = power;
            result->max_power = power;
            result->max_angle = angle;
        }
    }

    if (result->count == 0 || max_field <= 0.0)
        return 0;

    /*
       Estimate HPBW using the half-power
       threshold and linear interpolation.
    */

    double threshold = max_field * 0.5;
    double left_angle = result->max_angle;
    double right_angle = result->max_angle;

    int peak_index = 0;

    for (int i = 0; i < result->count; i++)
    {
        if (result->samples[i].power == max_field)
        {
            peak_index = i;
            break;
        }
    }

    /* Find left half-power crossing */
    for (int i = peak_index; i > 0; i--)
    {
        double p1 = result->samples[i - 1].power;
        double p2 = result->samples[i].power;

        if (p1 < threshold && p2 >= threshold)
        {
            double a1 = result->samples[i - 1].angle;
            double a2 = result->samples[i].angle;

            left_angle = a1 +
                (threshold - p1) * (a2 - a1) / (p2 - p1);

            break;
        }
    }

    /* Find right half-power crossing */
    for (int i = peak_index; i < result->count - 1; i++)
    {
        double p1 = result->samples[i].power;
        double p2 = result->samples[i + 1].power;

        if (p1 >= threshold && p2 < threshold)
        {
            double a1 = result->samples[i].angle;
            double a2 = result->samples[i + 1].angle;

            right_angle = a1 +
                (threshold - p1) * (a2 - a1) / (p2 - p1);

            break;
        }
    }

    result->hpbw = right_angle - left_angle;

    return 1;
}
