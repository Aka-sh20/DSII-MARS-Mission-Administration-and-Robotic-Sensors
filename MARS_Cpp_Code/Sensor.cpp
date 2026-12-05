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

#include "Sensor.h"

#include <cmath>

// Store the ID and type shared by all sensors.
Sensor::Sensor(const string& sensorId, const string& sensorType)
    : id(sensorId), type(sensorType)
{
}

// Return this sensor's ID.
const string& Sensor::getId() const
{
    return this->id;
}

// Return the kind of reading this sensor provides.
const string& Sensor::getType() const
{
    return this->type;
}

// Create a distance sensor with the given ID.
DistanceSensor::DistanceSensor(const string& sensorId)
    : Sensor(sensorId, "Distance")
{
}

// Measure how far the robot is from the base at (0, 0).
SensorReading DistanceSensor::read(const Robot& robot) const
{
    // In the simulation, the lab's base is at (0, 0).
    double x = robot.getX();
    double y = robot.getY();
    double distance = sqrt(x * x + y * y);

    return SensorReading(robot.getId(), getId(), getType(), distance);
}

// Create a location sensor with the given ID.
LocationSensor::LocationSensor(const string& sensorId)
    : Sensor(sensorId, "Location")
{
}

// Record the robot's current X and Y coordinates.
SensorReading LocationSensor::read(const Robot& robot) const
{
    return SensorReading(robot.getId(), getId(), getType(), robot.getX(), robot.getY());
}

// Create a battery sensor with the given ID.
BatterySensor::BatterySensor(const string& sensorId)
    : Sensor(sensorId, "Battery")
{
}

// Record the robot's current battery percentage.
SensorReading BatterySensor::read(const Robot& robot) const
{
    return SensorReading(robot.getId(), getId(), getType(), robot.getBatteryLevel());
}

// Change the sensor ID if it is valid.
bool Sensor::setId(const string& newId)
{
    if (newId.find_first_not_of(" \t\r\n\f\v") == string::npos ||
        newId.find_first_of("\r\n") != string::npos)
    {
        return false;
    }

    this->id = newId;
    return true;
}

// Change the sensor type only if this sensor accepts the new type.
bool Sensor::setType(const string& newType)
{
    if (newType.find_first_not_of(" \t\r\n\f\v") == string::npos ||
        newType.find_first_of("\r\n") != string::npos || !acceptsType(newType))
    {
        return false;
    }

    this->type = newType;
    return true;
}

// Check whether the sensors have the same ID and type.
bool Sensor::operator==(const Sensor& other) const
{
    return this->id == other.id && this->type == other.type;
}

// Allow any type at the base level and let specific sensors restrict it.
bool Sensor::acceptsType(const string&) const
{
    return true;
}

// Accept only the Distance type for this sensor.
bool DistanceSensor::acceptsType(const string& newType) const
{
    return newType == "Distance";
}

// Accept only the Location type for this sensor.
bool LocationSensor::acceptsType(const string& newType) const
{
    return newType == "Location";
}

// Accept only the Battery type for this sensor.
bool BatterySensor::acceptsType(const string& newType) const
{
    return newType == "Battery";
}
