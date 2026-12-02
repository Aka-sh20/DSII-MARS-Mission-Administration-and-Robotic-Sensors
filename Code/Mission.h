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
    Mission(const string& missionId, const string& assignedRobotId,
            int targetX, int targetY);
    virtual ~Mission() = default;

    const string& getId() const;
    const string& getRobotId() const;
    int getTargetX() const;
    int getTargetY() const;
    MissionStatus getStatus() const;
    string getStatusText() const;
    void setStatus(MissionStatus newStatus);
    bool operator==(const Mission& other) const;

    virtual string getType() const = 0;
    virtual bool run(Robot& robot, const vector<const Sensor*>& sensors,
                     vector<SensorReading>& readings) const = 0;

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
    SurveyMission(const string& missionId, const string& robotId, int x, int y);

    string getType() const override;
    bool run(Robot& robot, const vector<const Sensor*>& sensors,
             vector<SensorReading>& readings) const override;
};

class DeliveryMission : public Mission
{
public:
    DeliveryMission(const string& missionId, const string& robotId, int x, int y);

    string getType() const override;
    bool run(Robot& robot, const vector<const Sensor*>& sensors,
             vector<SensorReading>& readings) const override;
};

#endif
