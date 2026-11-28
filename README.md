
# Antenna Radiation Pattern Analyzer

## Description

Antenna Radiation Pattern Analyzer is a C-based project
designed to study the directional radiation characteristics
of different antenna models.

The project calculates normalized radiation intensity
at different observation angles and determines the
maximum radiation direction and half-power beamwidth.

## Features

- Half-wave dipole antenna analysis.
- Short dipole antenna analysis.
- Normalized radiation power calculation.
- Radiation power conversion into decibels.
- Maximum radiation direction identification.
- Half-power beamwidth estimation.
- User-defined angular range and step size.
- Modular C programming structure.
- Basic unit testing.

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Mathematical Library: math.h
- Build Tool: Makefile
- Version Control: Git and GitHub

## Repository Structure

```text
Antenna-Radiation-Pattern-Analyzer/
│
├── src/
│   ├── main.c
│   ├── algorithm.c
│   ├── utilities.c
│   └── project.h
│
├── tests/
│   └── test.c
│
├── data/
│   ├── sample_input.txt
│   └── sample_output.txt
│
├── docs/
│   └── working_principle.md
│
├── README.md
└── Makefile
|__ LICENSE
```

## Working Principle

The analyzer calculates antenna radiation power
using mathematical radiation pattern equations.

For a short dipole:

P(theta) = sin²(theta)

For a half-wave dipole:

P(theta) = [cos((pi/2)cos(theta))/sin(theta)]²

The calculated power is normalized and converted
into decibels.

The program identifies the maximum radiation angle
and estimates the half-power beamwidth.

Refer to `docs/working_principle.md` for detailed
mathematical explanations.

## Scope

1. Analyze the radiation patterns of half-wave dipole
   and short dipole antenna models.
2. Calculate normalized radiation power, maximum
   radiation direction, and half-power beamwidth.

## Limitations

1. Supports only two ideal dipole antenna models.
2. Does not consider mutual coupling or environmental effects.
3. Does not include antenna material and construction parameters.
4. Accuracy depends on the selected angular step size.
5. Does not perform real-time antenna measurements.

## Compilation

Run the following command from the project root:

```bash
make
```

## Execution

```bash
./antenna_analyzer
```

On Windows, the executable can be run using:

```bash
antenna_analyzer.exe
```

## Running Tests

Compile and execute the test program:

```bash
make test
```

## Sample Input

```text
1
0
180
15
```

## Sample Output

The program displays a table containing:

- Observation angle
- Normalized radiation power
- Radiation power in dB
- Maximum radiation direction
- Half-power beamwidth

Refer to `data/sample_output.txt`.

## Applications

- Antenna engineering education.
- Basic wireless communication studies.
- Dipole antenna radiation analysis.
- Electromagnetic theory learning.
- Understanding directional antenna characteristics.

## Author
Sainath Reddy

## Language
C Programming language

## Domain 
Electronics and Communication Engineering(ECE)

## License
Released under the MIT License.see LICENSE
