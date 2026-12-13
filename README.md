# Smart Sensor Monitoring & Calibration System

A C++ application that simulates a multi-sensor temperature monitoring system. It demonstrates sensor data validation, temperature calibration, statistical analysis, and classification of sensor readings.

## Project Overview

This project processes temperature readings from multiple simulated sensors. Each sensor contains a unique ID, a raw temperature reading, a calibration offset, and a validity status.

The application validates readings before processing them to prevent invalid sensor data from affecting the final statistics.

## Features

- **Sensor Data Management:** Stores sensor information using C++ structures and vectors.
- **Data Validation:** Checks temperature readings against an illustrative acceptable range of -40°C to 125°C.
- **Temperature Calibration:** Applies individual calibration offsets to valid readings.
- **Statistical Analysis:** Calculates average, minimum, and maximum temperatures.
- **Sensor Classification:** Classifies valid readings into low, normal, and high categories.
- **Invalid Data Handling:** Excludes invalid sensor readings from calculations and classification.

## How It Works

1. Initialize simulated sensor records.
2. Validate each sensor's raw temperature reading.
3. Apply calibration offsets to valid readings.
4. Display the sensor information and validity status.
5. Calculate temperature statistics using valid readings only.
6. Classify valid sensor readings.

## Technologies Used

- Language: C++
- Compiler: GCC (g++)
- Concepts: Structures, Vectors, Functions, Loops, Conditional Statements, Data Validation, and Statistical Processing.
- Development Environment: Visual Studio Code

## How to Compile and Run

Make sure GCC is installed and available in your system PATH.

Open PowerShell in the project directory and execute:

```powershell
g++ smart_sensor_monitor.cpp -o smart_sensor_monitor.exe
.\smart_sensor_monitor.exe
```

## Sample Test Data

The current implementation uses five predefined sensor records:

| Sensor ID | Raw Temperature | Calibration Offset |
|---|---:|---:|
| 101 | 15°C | +2°C |
| 102 | 20°C | -1°C |
| 103 | 35°C | +0.5°C |
| 104 | 40°C | -2°C |
| 105 | 9999°C | +0.5°C |

The fifth sensor is intentionally included as an invalid test case.

## Expected Processing Results

| Parameter | Result |
|---|---:|
| Valid Sensors | 4 |
| Invalid Sensors | 1 |
| Average Temperature | 27.375°C |
| Maximum Temperature | 38°C |
| Minimum Temperature | 17°C |

## Project Scope

This is currently a software-based sensor monitoring simulation using predefined test data. It does not yet collect readings from physical sensors or microcontrollers.

## Future Improvements

- Interactive sensor data input.
- Sensor data logging and CSV export.
- More comprehensive input validation.
- Automated test cases.
- Integration with physical sensors and embedded hardware.

## Author

**Jatin Takke**

Electronics and Telecommunication Engineering Student

Interested in Embedded Systems, Electronics, and Semiconductor Technology.

---

*This project is part of my ongoing practice in C++ programming and embedded-system-oriented software development.*
