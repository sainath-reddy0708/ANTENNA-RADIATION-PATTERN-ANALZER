
# Working Principle – Antenna Radiation Pattern Analyzer

## 1. Introduction

An antenna radiation pattern represents how an antenna radiates
electromagnetic energy in different directions.

This project uses mathematical equations to analyze the
radiation characteristics of two antenna models:
- Half-Wave Dipole Antenna
- Short Dipole Antenna

## 2. Input Parameters

The program accepts:
- Antenna type
- Starting observation angle
- Ending observation angle
- Angular step size

The observation angle ranges from 0 to 180 degrees.

## 3. Radiation Pattern Calculation

### Short Dipole Antenna

The normalized electric field is:

E(theta) = sin(theta)

The normalized radiation power is:

P(theta) = sin²(theta)

### Half-Wave Dipole Antenna

The normalized electric field is:

E(theta) = cos[(pi/2)cos(theta)] / sin(theta)

The normalized radiation power is:

P(theta) = |E(theta)|²

## 4. Decibel Conversion

The radiation power is converted into decibels using:

P(dB) = 10 log10(P)

Zero power is represented using a minimum display value
of -120 dB.

## 5. Maximum Radiation Direction

The program compares the calculated power values
at different observation angles.

The angle with the highest normalized radiation power
is identified as the maximum radiation direction.

## 6. Half-Power Beamwidth

Half-power beamwidth (HPBW) is the angular width
between the two half-power points surrounding the main lobe.

The half-power level is:

P = Pmax / 2

Linear interpolation is used to estimate the crossing
angles between adjacent samples.

HPBW = Right crossing angle - Left crossing angle

## 7. Output

The program displays:
- Observation angle
- Normalized radiation power
- Radiation power in decibels
- Maximum radiation power
- Maximum radiation direction
- Estimated half-power beamwidth

## 8. Conclusion

The project demonstrates the fundamental behavior of
dipole antenna radiation patterns through mathematical
modeling and numerical analysis using C programming.
