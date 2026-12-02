#include "Mission.h"

Mission::Mission(const string& missionId, const string& assignedRobotId,
                 int targetX, int targetY)
    : id(missionId), robotId(assignedRobotId), x(targetX), y(targetY),
      status(MissionStatus::Scheduled)
{
}

const string& Mission::getId() const
{
    return id;
}

const string& Mission::getRobotId() const
{
    return robotId;
}

int Mission::getTargetX() const
{
    return x;
}

int Mission::getTargetY() const
{
    return y;
}

MissionStatus Mission::getStatus() const
{
    return status;
}

string Mission::getStatusText() const
{
    if (status == MissionStatus::Completed)
    {
        return "Completed";
    }
    if (status == MissionStatus::Canceled)
    {
        return "Canceled";
    }
    return "Scheduled";
}

void Mission::setStatus(MissionStatus newStatus)
{
    status = newStatus;
}

bool Mission::operator==(const Mission& other) const
{
    return id == other.id;
}

SurveyMission::SurveyMission(const string& missionId, const string& robotId,
                             int x, int y)
    : Mission(missionId, robotId, x, y)
{
}

string SurveyMission::getType() const
{
    return "Survey";
}

bool SurveyMission::run(Robot& robot, const vector<const Sensor*>& sensors,
                        vector<SensorReading>& readings) const
{
    if (robot.getId() != getRobotId() || sensors.empty())
    {
        return false;
    }

    // Take readings at the destination before changing the original robot.
    Robot surveyRobot(robot);
    surveyRobot.setPosition(getTargetX(), getTargetY());
    vector<SensorReading> newReadings;
    vector<const Sensor*>::size_type index = 0;

    while (index < sensors.size())
    {
        if (sensors[index] == nullptr)
        {
            return false;
        }

        newReadings.push_back(sensors[index]->read(surveyRobot));
        index++;
    }

    // Append all the new readings to the existing log.
    readings.insert(readings.end(), newReadings.begin(), newReadings.end());
    robot.setPosition(getTargetX(), getTargetY());
    return true;
}

DeliveryMission::DeliveryMission(const string& missionId, const string& robotId,
                                 int x, int y)
    : Mission(missionId, robotId, x, y)
{
}

string DeliveryMission::getType() const
{
    return "Delivery";
}

// A delivery uses battery power and does not collect survey readings.
bool DeliveryMission::run(Robot& robot, const vector<const Sensor*>&,
                          vector<SensorReading>&) const
{
    const int batteryNeeded = 10;

    if (robot.getId() != getRobotId() || robot.getBatteryLevel() < batteryNeeded)
    {
        return false;
    }

    robot.setPosition(getTargetX(), getTargetY());
    robot.setBatteryLevel(robot.getBatteryLevel() - batteryNeeded);
    return true;
}
