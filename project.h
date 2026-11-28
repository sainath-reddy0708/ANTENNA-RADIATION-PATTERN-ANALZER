
#ifndef PROJECT_H
#define PROJECT_H

#define MAX_SAMPLES 721
#define PI 3.14159265358979323846
#define DB_FLOOR -120.0

typedef enum {
    HALF_WAVE_DIPOLE = 1,
    SHORT_DIPOLE = 2
} AntennaType;

typedef struct {
    double angle;
    double power;
    double power_db;
} PatternSample;

typedef struct {
    AntennaType type;
    double start_angle;
    double end_angle;
    double step_angle;
} AnalyzerConfig;

typedef struct {
    PatternSample samples[MAX_SAMPLES];
    int count;
    double max_power;
    double max_angle;
    double hpbw;
} PatternResult;

/* Algorithm functions */
double calculate_radiation_power(
    AntennaType type,
    double angle
);

int analyze_pattern(
    const AnalyzerConfig *config,
    PatternResult *result
);

/* Utility functions */
double degrees_to_radians(double degrees);
double power_to_db(double power);
void display_results(const PatternResult *result);
int validate_config(const AnalyzerConfig *config);

#endif
