#ifndef SENSOR_H
#define SENSOR_H

#include "Robot.h"
#include "SensorReading.h"

#include <string>

using namespace std;

class Sensor
{
public:
    Sensor(const string& sensorId, const string& sensorType);
    virtual ~Sensor() = default;

    const string& getId() const;
    const string& getType() const;

    // Each derived sensor provides its own version of read().
    virtual SensorReading read(const Robot& robot) const = 0;

private:
    string id;
    string type;
};

class DistanceSensor : public Sensor
{
public:
    DistanceSensor(const string& sensorId);
    SensorReading read(const Robot& robot) const override;
};

class LocationSensor : public Sensor
{
public:
    LocationSensor(const string& sensorId);
    SensorReading read(const Robot& robot) const override;
};

class BatterySensor : public Sensor
{
public:
    BatterySensor(const string& sensorId);
    SensorReading read(const Robot& robot) const override;
};

#endif
