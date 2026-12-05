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

#ifndef MISSION_H
#define MISSION_H

#include "Sensor.h"

#include <string>
#include <vector>

using namespace std;

enum class MissionStatus
{
    Scheduled,
    Completed,
    Canceled
};

class Mission
{
public:
    // Set the mission ID, assigned robot, target position, and starting status.
    Mission(const string& missionId, const string& assignedRobotId,
            const int targetX, const int targetY);
    // Copy the shared mission details from another object of the same type.
    Mission(const Mission& other) = default;
    // Let the correct mission type clean up when it is deleted through a Mission pointer.
    virtual ~Mission() = default;

    // Return this mission's ID.
    const string& getId() const;
    // Return the ID of the robot assigned to the mission.
    const string& getRobotId() const;
    // Return the X coordinate of the target.
    int getTargetX() const;
    // Return the Y coordinate of the target.
    int getTargetY() const;
    // Return the current mission status.
    MissionStatus getStatus() const;
    // Turn the mission status into text for display or storage.
    string getStatusText() const;
    // Update the current mission status.
    void setStatus(const MissionStatus newStatus);
    // Check whether the missions share the same ID.
    bool operator==(const Mission& other) const;

    // Let each kind of mission provide its own type name.
    virtual string getType() const = 0;
    // Let each kind of mission decide how to finish its work.
    virtual bool run(Robot& robot, const vector<const Sensor*>& sensors,
                     vector<SensorReading>& readings) const = 0;

    // Change the mission ID after checking that it is valid.
    bool setId(const string& newId);
    // Change the assigned robot ID after checking that it is valid.
    bool setRobotId(const string& newRobotId);
    // Change the target X coordinate.
    void setTargetX(const int newX);
    // Change the target Y coordinate.
    void setTargetY(const int newY);

private:
    string id;
    string robotId;
    int x;
    int y;
    MissionStatus status;
};

class SurveyMission : public Mission
{
public:
    // Create a survey mission for the given robot and target.
    SurveyMission(const string& missionId, const string& robotId, const int x, const int y);
    // Copy the survey mission from another object of the same type.
    SurveyMission(const SurveyMission& other) = default;

    // Return Survey as the mission type.
    string getType() const override;
    // Collect sensor readings at the target and move the robot there if the survey
    // succeeds.
    bool run(Robot& robot, const vector<const Sensor*>& sensors,
             vector<SensorReading>& readings) const override;
};

class DeliveryMission : public Mission
{
public:
    // Create a delivery mission for the given robot and target.
    DeliveryMission(const string& missionId, const string& robotId, const int x, const int y);
    // Copy the delivery mission from another object of the same type.
    DeliveryMission(const DeliveryMission& other) = default;

    // Return Delivery as the mission type.
    string getType() const override;
    // Move the assigned robot to the target if it has enough battery, then use 10 battery
    // points.
    bool run(Robot& robot, const vector<const Sensor*>& sensors,
             vector<SensorReading>& readings) const override;
};

// Print the mission's ID, robot, type, target, and status.
ostream& operator<<(ostream& output, const Mission& mission);

#endif
