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

#ifndef SENSOR_H
#define SENSOR_H

#include "Robot.h"
#include "SensorReading.h"

#include <string>

using namespace std;

class Sensor
{
public:
    // Store the ID and type shared by all sensors.
    Sensor(const string& sensorId, const string& sensorType);
    // Copy the sensor from another object of the same type.
    Sensor(const Sensor& other) = default;
    // Let the correct sensor type clean up when it is deleted through a Sensor pointer.
    virtual ~Sensor() = default;

    // Return this sensor's ID.
    const string& getId() const;
    // Return the kind of reading this sensor provides.
    const string& getType() const;

    // Let each sensor type decide how to create a reading from the robot.
    virtual SensorReading read(const Robot& robot) const = 0;

    // Change the sensor ID if it is valid.
    bool setId(const string& newId);
    // Change the sensor type only if this sensor accepts the new type.
    bool setType(const string& newType);
    // Check whether the sensors have the same ID and type.
    bool operator==(const Sensor& other) const;

private:
    // Allow any type at the base level and let specific sensors restrict it.
    virtual bool acceptsType(const string& newType) const;

    string id;
    string type;
};

class DistanceSensor : public Sensor
{
public:
    // Create a distance sensor with the given ID.
    DistanceSensor(const string& sensorId);
    // Copy the distance sensor from another object of the same type.
    DistanceSensor(const DistanceSensor& other) = default;
    // Measure how far the robot is from the base at (0, 0).
    SensorReading read(const Robot& robot) const override;

private:
    // Accept only the Distance type for this sensor.
    bool acceptsType(const string& newType) const override;
};

class LocationSensor : public Sensor
{
public:
    // Create a location sensor with the given ID.
    LocationSensor(const string& sensorId);
    // Copy the location sensor from another object of the same type.
    LocationSensor(const LocationSensor& other) = default;
    // Record the robot's current X and Y coordinates.
    SensorReading read(const Robot& robot) const override;

private:
    // Accept only the Location type for this sensor.
    bool acceptsType(const string& newType) const override;
};

class BatterySensor : public Sensor
{
public:
    // Create a battery sensor with the given ID.
    BatterySensor(const string& sensorId);
    // Copy the battery sensor from another object of the same type.
    BatterySensor(const BatterySensor& other) = default;
    // Record the robot's current battery percentage.
    SensorReading read(const Robot& robot) const override;

private:
    // Accept only the Battery type for this sensor.
    bool acceptsType(const string& newType) const override;
};

#endif
