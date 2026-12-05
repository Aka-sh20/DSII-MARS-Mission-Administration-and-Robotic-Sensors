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

#include "Mission.h"

// Set the mission ID, assigned robot, target position, and starting status.
Mission::Mission(const string& missionId, const string& assignedRobotId,
                 const int targetX, const int targetY)
    : id(missionId), robotId(assignedRobotId), x(targetX), y(targetY),
      status(MissionStatus::Scheduled)
{
}

// Return this mission's ID.
const string& Mission::getId() const
{
    return this->id;
}

// Return the ID of the robot assigned to the mission.
const string& Mission::getRobotId() const
{
    return this->robotId;
}

// Return the X coordinate of the target.
int Mission::getTargetX() const
{
    return this->x;
}

// Return the Y coordinate of the target.
int Mission::getTargetY() const
{
    return this->y;
}

// Return the current mission status.
MissionStatus Mission::getStatus() const
{
    return this->status;
}

// Turn the mission status into text for display or storage.
string Mission::getStatusText() const
{
    if (this->status == MissionStatus::Completed)
    {
        return "Completed";
    }
    if (this->status == MissionStatus::Canceled)
    {
        return "Canceled";
    }
    return "Scheduled";
}

// Update the current mission status.
void Mission::setStatus(const MissionStatus newStatus)
{
    this->status = newStatus;
}

// Check whether the missions share the same ID.
bool Mission::operator==(const Mission& other) const
{
    return this->id == other.id;
}

// Create a survey mission for the given robot and target.
SurveyMission::SurveyMission(const string& missionId, const string& robotId,
                             const int x, const int y)
    : Mission(missionId, robotId, x, y)
{
}

// Return Survey as the mission type.
string SurveyMission::getType() const
{
    return "Survey";
}

// Collect sensor readings at the target and move the robot there if the survey succeeds.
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

// Create a delivery mission for the given robot and target.
DeliveryMission::DeliveryMission(const string& missionId, const string& robotId,
                                 const int x, const int y)
    : Mission(missionId, robotId, x, y)
{
}

// Return Delivery as the mission type.
string DeliveryMission::getType() const
{
    return "Delivery";
}

// Move the assigned robot to the target if it has enough battery, then use 10 battery
// points.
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

// Change the mission ID after checking that it is valid.
bool Mission::setId(const string& newId)
{
    if (newId.find_first_not_of(" \t\r\n\f\v") == string::npos ||
        newId.find_first_of("\r\n") != string::npos)
    {
        return false;
    }

    this->id = newId;
    return true;
}

// Change the assigned robot ID after checking that it is valid.
bool Mission::setRobotId(const string& newRobotId)
{
    if (newRobotId == "UNASSIGNED" ||
        newRobotId.find_first_not_of(" \t\r\n\f\v") == string::npos ||
        newRobotId.find_first_of("\r\n") != string::npos)
    {
        return false;
    }

    this->robotId = newRobotId;
    return true;
}

// Change the target X coordinate.
void Mission::setTargetX(const int newX)
{
    this->x = newX;
}

// Change the target Y coordinate.
void Mission::setTargetY(const int newY)
{
    this->y = newY;
}

// Print the mission's ID, robot, type, target, and status.
ostream& operator<<(ostream& output, const Mission& mission)
{
    output << mission.getId() << " | " << mission.getType()
           << " | Robot: " << mission.getRobotId()
           << " | Target: (" << mission.getTargetX() << ", " << mission.getTargetY() << ")"
           << " | " << mission.getStatusText();
    return output;
}
