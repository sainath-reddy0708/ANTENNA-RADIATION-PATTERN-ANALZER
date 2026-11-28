
#include <stdio.h>
#include "project.h"

int main(void)
{
    AnalyzerConfig config;
    PatternResult result;

    int choice;

    printf("====================================\n");
    printf(" ANTENNA RADIATION PATTERN ANALYZER\n");
    printf("====================================\n");

    printf("\nSelect Antenna Type:\n");
    printf("1. Half-Wave Dipole\n");
    printf("2. Short Dipole\n");

    printf("\nEnter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    config.type = (AntennaType)choice;

    printf("Enter starting angle (degrees): ");

    if (scanf("%lf", &config.start_angle) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Enter ending angle (degrees): ");

    if (scanf("%lf", &config.end_angle) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Enter angular step size (degrees): ");

    if (scanf("%lf", &config.step_angle) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    if (!validate_config(&config))
    {
        printf("\nInvalid configuration!\n");
        printf("Check antenna type, angle range and step size.\n");
        return 1;
    }

    if (!analyze_pattern(&config, &result))
    {
        printf("\nUnable to analyze antenna pattern.\n");
        return 1;
    }

    display_results(&result);

    return 0;
}
