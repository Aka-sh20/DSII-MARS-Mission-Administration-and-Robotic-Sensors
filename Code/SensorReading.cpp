#include "SensorReading.h"

SensorReading::SensorReading(const string& robotId, const string& sensorId,
                             const string& type, double firstValue, double secondValue)
    : robotId(robotId), sensorId(sensorId), type(type),
      firstValue(firstValue), secondValue(secondValue)
{
}

const string& SensorReading::getRobotId() const
{
    return robotId;
}

const string& SensorReading::getSensorId() const
{
    return sensorId;
}

const string& SensorReading::getType() const
{
    return type;
}

double SensorReading::getFirstValue() const
{
    return firstValue;
}

double SensorReading::getSecondValue() const
{
    return secondValue;
}

ostream& operator<<(ostream& output, const SensorReading& reading)
{
    output << reading.getSensorId() << " | " << reading.getRobotId() << " | ";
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
