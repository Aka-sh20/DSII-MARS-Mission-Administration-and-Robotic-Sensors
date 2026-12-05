/////////////////////////////////////////////////////////
// Name: Akashkumar Dilipbhai Patel
// Course Name: Data Structure II
// Professor Name: Dr G
// Semester: Fall
// year: 2026
// description: Part of MARS, a C++ project that manages robots, sensors, and missions.
// Reference: I used ChatGPT, Stack Overflow, my lecture notes, and GeeksforGeeks as references while working on
//            this project.
/////////////////////////////////////////////////////////

#ifndef SENSOR_READING_H
#define SENSOR_READING_H

#include <iostream>
#include <string>

using namespace std;

class SensorReading
{
public:
    // Store a reading with the robot ID, sensor ID, type, and measured values.
    SensorReading(const string& robotId, const string& sensorId,
                  const string& type, const double firstValue, const double secondValue = 0);
    // Copy the reading from another object of the same type.
    SensorReading(const SensorReading& other) = default;

    // Return the robot ID stored with the reading.
    const string& getRobotId() const;
    // Return the ID of the sensor that created the reading.
    const string& getSensorId() const;
    // Return the type of measurement in this reading.
    const string& getType() const;
    // Return the first number stored in the reading.
    double getFirstValue() const;
    // Return the second number, which holds the Y coordinate for a location reading.
    double getSecondValue() const;

    // Change the robot ID tied to this reading if the ID is valid.
    bool setRobotId(const string& id);
    // Change the sensor ID tied to this reading if the ID is valid.
    bool setSensorId(const string& id);
    // Change the reading type if it is compatible with the first value.
    bool setType(const string& newType);
    // Replace the first value after checking it against the reading type.
    bool setFirstValue(const double value);
    // Replace the second value if it is a finite number.
    bool setSecondValue(const double value);

    // Print a reading with the right format for its measurement type.
    friend ostream& operator<<(ostream& output, const SensorReading& reading);

private:
    string robotId;
    string sensorId;
    string type;
    double firstValue;
    // Only the location sensor uses this second number for its Y coordinate.
    double secondValue;
};

// Print a reading with the right format for its measurement type.
ostream& operator<<(ostream& output, const SensorReading& reading);

#endif
