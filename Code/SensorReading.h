#ifndef SENSOR_READING_H
#define SENSOR_READING_H

#include <iostream>
#include <string>

using namespace std;

class SensorReading
{
public:
    SensorReading(const string& robotId, const string& sensorId,
                  const string& type, double firstValue, double secondValue = 0);

    const string& getRobotId() const;
    const string& getSensorId() const;
    const string& getType() const;
    double getFirstValue() const;
    double getSecondValue() const;

private:
    string robotId;
    string sensorId;
    string type;
    double firstValue;
    // Only the location sensor uses this second number for its Y coordinate.
    double secondValue;
};

ostream& operator<<(ostream& output, const SensorReading& reading);

#endif
