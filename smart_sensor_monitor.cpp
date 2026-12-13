
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Sensor {
    int sensorID;
    float rawTemperature;
    float calibratedTemperature;
    float humidity;
    float calibrationOffset;
    bool isValid;
};

void displaySensors(const vector<Sensor> &sensors)
{
    if (sensors.empty()) {
        cout << "No sensors to display.\n";
        return;
    }

    for (int i = 0; i < sensors.size(); i++) {
        cout << "\nSensor ID: " << sensors[i].sensorID << endl;
        cout << "Raw Temperature: " << sensors[i].rawTemperature << endl;

        if (sensors[i].isValid) {
            cout << "Calibrated Temperature: "
                 << sensors[i].calibratedTemperature << endl;
        }
        else {
            cout << "Calibrated Temperature: Invalid reading\n";
        }

        cout << "Humidity: " << sensors[i].humidity << endl;
        cout << "Status: " << (sensors[i].isValid ? "Valid" : "Invalid") << endl;
    }
}

float calculateAverage(const vector<Sensor> &sensors)
{
    float sum = 0.0;
    int validCount = 0;

    for (int i = 0; i < sensors.size(); i++) {
        if (!sensors[i].isValid) {
            continue;
        }

        sum += sensors[i].calibratedTemperature;
        validCount++;
    }

    if (validCount == 0) {
        cout << "No valid sensor readings available.\n";
        return 0.0;
    }

    return sum / validCount;
}

void findExtremes(const vector<Sensor> &sensors,
                  float &maximum, float &minimum)
{
    bool foundValid = false;

    for (int i = 0; i < sensors.size(); i++) {
        if (!sensors[i].isValid) {
            continue;
        }

        if (!foundValid) {
            maximum = sensors[i].calibratedTemperature;
            minimum = sensors[i].calibratedTemperature;
            foundValid = true;
            continue;
        }

        if (sensors[i].calibratedTemperature > maximum) {
            maximum = sensors[i].calibratedTemperature;
        }

        if (sensors[i].calibratedTemperature < minimum) {
            minimum = sensors[i].calibratedTemperature;
        }
    }

    if (!foundValid) {
        cout << "No valid readings available to find extremes.\n";
        return;
    }

    cout << "\nMaximum Temperature: " << maximum << endl;
    cout << "Minimum Temperature: " << minimum << endl;
}

void classifySensors(const vector<Sensor> &sensors)
{
    int highCount = 0;
    int normalCount = 0;
    int lowCount = 0;

    for (int i = 0; i < sensors.size(); i++) {
        if (!sensors[i].isValid) {
            continue;
        }

        if (sensors[i].calibratedTemperature > 35.0) {
            highCount++;
        }
        else if (sensors[i].calibratedTemperature >= 20.0 &&
                 sensors[i].calibratedTemperature <= 35.0) {
            normalCount++;
        }
        else {
            lowCount++;
        }
    }

    cout << "\nHigh Temperature Count: " << highCount << endl;
    cout << "Normal Temperature Count: " << normalCount << endl;
    cout << "Low Temperature Count: " << lowCount << endl;
}

float calibrateTemperature(float rawTemperature,
                           float offset, bool isValid)
{
    if (isValid) {
        return rawTemperature + offset;
    }

    return 0.0;
}

void validateSensors(vector<Sensor> &sensors)
{
    for (int i = 0; i < sensors.size(); i++) {
        if (sensors[i].rawTemperature < -40.0 ||
            sensors[i].rawTemperature > 125.0) {

            sensors[i].isValid = false;

            cout << "Sensor ID " << sensors[i].sensorID
                 << " has an invalid reading.\n";
        }
        else {
            sensors[i].isValid = true;

            cout << "Sensor ID " << sensors[i].sensorID
                 << " has a valid reading.\n";
        }
    }
}

int main()
{
    vector<Sensor> sensors;

    sensors.push_back({101, 15.0, 0.0, 65.0, 2.0});
    sensors.push_back({102, 20.0, 0.0, 80.0, -1.0});
    sensors.push_back({103, 35.0, 0.0, 55.0, 0.5});
    sensors.push_back({104, 40.0, 0.0, 70.0, -2.0});
    sensors.push_back({105, 9999.0, 0.0, 55.0, 0.5});

    if (sensors.empty()) {
        cout << "No sensor data available.\n";
        return 0;
    }

    validateSensors(sensors);

    for (int i = 0; i < sensors.size(); i++) {
        sensors[i].calibratedTemperature =
            calibrateTemperature(
                sensors[i].rawTemperature,
                sensors[i].calibrationOffset,
                sensors[i].isValid
            );
    }

    displaySensors(sensors);

    float maximum = 0.0;
    float minimum = 0.0;

    float average = calculateAverage(sensors);

    cout << "\nAverage Temperature: " << average << endl;

    findExtremes(sensors, maximum, minimum);

    classifySensors(sensors);

    return 0;
}
