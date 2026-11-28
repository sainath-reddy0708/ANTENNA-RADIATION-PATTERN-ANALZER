
#include <stdio.h>
#include <math.h>
#include "../src/project.h"

#define TOLERANCE 0.0001

int main(void)
{
    int passed = 0;
    int failed = 0;

    AnalyzerConfig config;
    PatternResult result;

    printf("ANTENNA ANALYZER TEST SUITE\n");
    printf("===========================\n");

    /* Test 1: Short dipole at 90 degrees */
    double power = calculate_radiation_power(
        SHORT_DIPOLE, 90.0);

    if (fabs(power - 1.0) < TOLERANCE)
    {
        printf("Test 1 PASSED: Short dipole maximum.\n");
        passed++;
    }
    else
    {
        printf("Test 1 FAILED.\n");
        failed++;
    }

    /* Test 2: Short dipole at 0 degrees */
    power = calculate_radiation_power(
        SHORT_DIPOLE, 0.0);

    if (fabs(power) < TOLERANCE)
    {
        printf("Test 2 PASSED: Short dipole null.\n");
        passed++;
    }
    else
    {
        printf("Test 2 FAILED.\n");
        failed++;
    }

    /* Test 3: Half-wave dipole at 90 degrees */
    power = calculate_radiation_power(
        HALF_WAVE_DIPOLE, 90.0);

    if (fabs(power - 1.0) < TOLERANCE)
    {
        printf("Test 3 PASSED: Half-wave maximum.\n");
        passed++;
    }
    else
    {
        printf("Test 3 FAILED.\n");
        failed++;
    }

    /* Test 4: Configuration validation */
    config.type = SHORT_DIPOLE;
    config.start_angle = 0.0;
    config.end_angle = 180.0;
    config.step_angle = 10.0;

    if (validate_config(&config))
    {
        printf("Test 4 PASSED: Valid configuration.\n");
        passed++;
    }
    else
    {
        printf("Test 4 FAILED.\n");
        failed++;
    }

    /* Test 5: Invalid configuration */
    config.step_angle = 0.0;

    if (!validate_config(&config))
    {
        printf("Test 5 PASSED: Invalid input detected.\n");
        passed++;
    }
    else
    {
        printf("Test 5 FAILED.\n");
        failed++;
    }

    /* Test 6: Complete pattern analysis */
    config.type = HALF_WAVE_DIPOLE;
    config.start_angle = 0.0;
    config.end_angle = 180.0;
    config.step_angle = 10.0;

    if (analyze_pattern(&config, &result) &&
        result.count == 19 &&
        fabs(result.max_angle - 90.0) < TOLERANCE)
    {
        printf("Test 6 PASSED: Pattern analysis.\n");
        passed++;
    }
    else
    {
        printf("Test 6 FAILED.\n");
        failed++;
    }

    printf("\n===========================\n");
    printf("Passed Tests: %d\n", passed);
    printf("Failed Tests: %d\n", failed);
    printf("===========================\n");

    return failed == 0 ? 0 : 1;
}
