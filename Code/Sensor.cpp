#include "Sensor.h"

#include <cmath>

Sensor::Sensor(const string& sensorId, const string& sensorType)
    : id(sensorId), type(sensorType)
{
}

const string& Sensor::getId() const
{
    return id;
}

const string& Sensor::getType() const
{
    return type;
}

DistanceSensor::DistanceSensor(const string& sensorId)
    : Sensor(sensorId, "Distance")
{
}

SensorReading DistanceSensor::read(const Robot& robot) const
{
    // In the simulation, the lab's base is at (0, 0).
    double x = robot.getX();
    double y = robot.getY();
    double distance = sqrt(x * x + y * y);

    return SensorReading(robot.getId(), getId(), getType(), distance);
}

LocationSensor::LocationSensor(const string& sensorId)
    : Sensor(sensorId, "Location")
{
}

SensorReading LocationSensor::read(const Robot& robot) const
{
    return SensorReading(robot.getId(), getId(), getType(), robot.getX(), robot.getY());
}

BatterySensor::BatterySensor(const string& sensorId)
    : Sensor(sensorId, "Battery")
{
}

SensorReading BatterySensor::read(const Robot& robot) const
{
    return SensorReading(robot.getId(), getId(), getType(), robot.getBatteryLevel());
}
