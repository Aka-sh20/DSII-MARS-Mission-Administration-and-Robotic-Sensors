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

#include "SensorReading.h"

#include <cmath>

// Reject blank IDs and IDs that contain a line break.
static bool validReadingId(const string& id)
{
    return id.find_first_not_of(" \t\r\n\f\v") != string::npos &&
           id.find_first_of("\r\n") == string::npos;
}

// Check that the first value is a finite number in the range for its sensor type.
static bool validFirstValue(const string& type, const double value)
{
    if (!isfinite(value))
    {
        return false;
    }

    const bool isLocation = type == "Location";
    const bool isValidDistance = type == "Distance" && value >= 0;
    const bool isValidBattery = type == "Battery" && value >= 0 && value <= 100;
    return isLocation || isValidDistance || isValidBattery;
}

// Store a reading with the robot ID, sensor ID, type, and measured values.
SensorReading::SensorReading(const string& robotId, const string& sensorId,
                             const string& type, const double firstValue, const double secondValue)
    : robotId(robotId), sensorId(sensorId), type(type),
      firstValue(firstValue), secondValue(secondValue)
{
}

// Return the robot ID stored with the reading.
const string& SensorReading::getRobotId() const
{
    return this->robotId;
}

// Return the ID of the sensor that created the reading.
const string& SensorReading::getSensorId() const
{
    return this->sensorId;
}

// Return the type of measurement in this reading.
const string& SensorReading::getType() const
{
    return this->type;
}

// Return the first number stored in the reading.
double SensorReading::getFirstValue() const
{
    return this->firstValue;
}

// Return the second number, which holds the Y coordinate for a location reading.
double SensorReading::getSecondValue() const
{
    return this->secondValue;
}

// Print a reading with the right format for its measurement type.
ostream& operator<<(ostream& output, const SensorReading& reading)
{
    output << reading.sensorId << " | " << reading.robotId << " | ";
    output << reading.getType() << ": ";

    if (reading.getType() == "Location")
    {
        output << "(" << reading.getFirstValue() << ", " << reading.getSecondValue() << ")";
    }
    else if (reading.getType() == "Battery")
    {
        output << reading.getFirstValue() << "%";
    }
    else
    {
        output << reading.getFirstValue() << " units from base";
    }

    return output;
}

// Change the robot ID tied to this reading if the ID is valid.
bool SensorReading::setRobotId(const string& id)
{
    if (id == "UNASSIGNED" || !validReadingId(id))
    {
        return false;
    }

    this->robotId = id;
    return true;
}

// Change the sensor ID tied to this reading if the ID is valid.
bool SensorReading::setSensorId(const string& id)
{
    if (!validReadingId(id))
    {
        return false;
    }

    this->sensorId = id;
    return true;
}

// Change the reading type if it is compatible with the first value.
bool SensorReading::setType(const string& newType)
{
    if (!validFirstValue(newType, this->firstValue))
    {
        return false;
    }

    this->type = newType;
    return true;
}

// Replace the first value after checking it against the reading type.
bool SensorReading::setFirstValue(const double value)
{
    if (!validFirstValue(this->type, value))
    {
        return false;
    }

    this->firstValue = value;
    return true;
}

// Replace the second value if it is a finite number.
bool SensorReading::setSecondValue(const double value)
{
    if (!isfinite(value))
    {
        return false;
    }

    this->secondValue = value;
    return true;
}
