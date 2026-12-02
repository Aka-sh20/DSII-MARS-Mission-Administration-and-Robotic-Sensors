#ifndef ROBOTICS_LAB_H
#define ROBOTICS_LAB_H

#include "Command.h"
#include "CommandStack.h"
#include "Mission.h"
#include "MissionQueue.h"

#include <memory>
#include <unordered_map>
#include <vector>

using namespace std;

class RoboticsLab
{
public:
    RoboticsLab() = default;
    RoboticsLab(const RoboticsLab& other);
    RoboticsLab& operator=(const RoboticsLab& other);
    ~RoboticsLab() = default;

    bool addRobot(const string& id, const string& name, int x, int y);
    const Robot* findRobot(const string& id) const;
    vector<Robot> findRobotsByName(const string& name) const;
    vector<Robot> robotsByBattery() const;
    bool renameRobot(const string& id, const string& name);
    bool updateBattery(const string& id, int battery);
    bool deleteRobot(const string& id);

    bool attachSensor(const string& robotId, const string& sensorId, const string& type,
                      string* errorMessage = nullptr);
    string findSensorOwner(const string& sensorId) const;
    bool detachSensor(const string& robotId, const string& sensorId);
    vector<const Sensor*> getSensors(const string& robotId) const;
    bool collectReadings(const string& robotId);
    vector<SensorReading> getReadings(const string& robotId) const;
    const vector<SensorReading>& getAllReadings() const;
    bool restoreReading(const SensorReading& reading);

    bool scheduleMission(const string& id, const string& robotId, const string& type, int x, int y);
    bool restoreMission(const string& id, const string& robotId, const string& type,
                        int x, int y, MissionStatus status);
    const Mission* findMission(const string& id) const;
    vector<const Mission*> getMissionQueue() const;
    vector<const Mission*> getMissions() const;
    string runNextMission();
    bool cancelMission(const string& id);
    bool deleteMission(const string& id);

    bool moveRobot(const string& id, int x, int y);
    bool undoMove(const string& id);
    bool replayMove(const string& id);
    vector<Command> getCommandHistory(const string& id, bool replay) const;
    bool restoreCommand(const Command& command, bool replay);
    bool commandHistoryMatchesRobots() const;
    void swapContents(RoboticsLab& other);
    bool seedDemo();

private:
    unordered_map<string, Robot> robots;
    unordered_map<string, vector<unique_ptr<Sensor>>> sensors;
    unordered_map<string, unique_ptr<Mission>> missions;
    MissionQueue<string> missionQueue;
    unordered_map<string, CommandStack<Command>> undoHistory;
    unordered_map<string, CommandStack<Command>> replayHistory;
    vector<SensorReading> readings;
};

#endif
