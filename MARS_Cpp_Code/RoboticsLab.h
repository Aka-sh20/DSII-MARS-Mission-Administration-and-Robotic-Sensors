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
    using SensorAttachments = unordered_map<string, vector<const Sensor*>>;
    using CommandHistories = unordered_map<string, vector<Command>>;

    // Start with no robots, missions, sensors, or saved readings.
    RoboticsLab() = default;
    // Build an independent copy of the lab and its owned records.
    RoboticsLab(const RoboticsLab& other);
    // Replace this lab with an independent copy of another lab.
    RoboticsLab& operator=(const RoboticsLab& other);
    // Let the containers release the records and objects they own.
    ~RoboticsLab() = default;

    // Add a robot if its ID and name are valid and the ID is available.
    bool addRobot(const string& id, const string& name, const int x, const int y);
    // Find a robot by ID and return nullptr if it does not exist.
    const Robot* findRobot(const string& id) const;
    // Return every robot whose name matches the search.
    vector<Robot> findRobotsByName(const string& name) const;
    // Return the robots sorted from highest to lowest battery level.
    vector<Robot> robotsByBattery() const;
    // Find the robot by ID and give it a valid new name.
    bool renameRobot(const string& id, const string& name);
    // Find the robot and update its battery level if the value is valid.
    bool updateBattery(const string& id, const int battery);
    // Delete a robot and its related data if no mission still uses it.
    bool deleteRobot(const string& id);

    // Create and attach the requested sensor to an existing robot.
    bool attachSensor(const string& robotId, const string& sensorId, const string& type,
                      string* const errorMessage = nullptr);
    // Return the robot ID that owns the sensor, or an empty string if none does.
    string findSensorOwner(const string& sensorId) const;
    // Remove the given sensor from the robot that owns it.
    bool detachSensor(const string& robotId, const string& sensorId);
    // Return the sensors currently attached to the given robot.
    vector<const Sensor*> getSensors(const string& robotId) const;
    // Read each attached sensor and add the readings to the lab log.
    bool collectReadings(const string& robotId);
    // Return the readings recorded for one robot.
    vector<SensorReading> getReadings(const string& robotId) const;
    // Give read-only access to all saved sensor readings.
    const vector<SensorReading>& getAllReadings() const;
    // Check a saved reading and add it back to the log if it is valid.
    bool restoreReading(const SensorReading& reading);

    // Create a scheduled mission and add it to the end of the queue.
    bool scheduleMission(const string& id, const string& robotId, const string& type, const int x, const int y);
    // Restore a saved mission and queue it only if its status is scheduled.
    bool restoreMission(const string& id, const string& robotId, const string& type,
                        const int x, const int y, const MissionStatus status);
    // Find a mission by ID and return nullptr if it does not exist.
    const Mission* findMission(const string& id) const;
    // Return the pending missions in the order they will run.
    vector<const Mission*> getMissionQueue() const;
    // Return all mission records sorted by their IDs.
    vector<const Mission*> getMissions() const;
    // Try to run the next mission and return a message about what happened.
    string runNextMission();
    // Take a pending mission out of the queue and mark it canceled.
    bool cancelMission(const string& id);
    // Remove a mission record after it is completed or canceled.
    bool deleteMission(const string& id);

    // Move a robot, record the move for undo, and clear that robot's redo history.
    bool moveRobot(const string& id, const int x, const int y);
    // Go back one move and save it so the user can redo it.
    bool undoMove(const string& id);
    // Redo the last undone move and put it back in the undo history.
    bool replayMove(const string& id);
    // Return the undo or redo history for one robot.
    vector<Command> getCommandHistory(const string& id, const bool replay) const;
    // Add a saved move to the right history if it fits the other moves.
    bool restoreCommand(const Command& command, const bool replay);
    // Check that the saved history agrees with the robots' current positions.
    bool commandHistoryMatchesRobots() const;
    // Exchange all lab records and histories with another lab.
    void swapContents(RoboticsLab& other);
    // Add sample robots, sensors, and missions when the lab has no robots.
    bool seedDemo();

    // Return a copy of all robot records.
    vector<Robot> getRobots() const;
    // Validate new robot records and check that existing records still refer to valid
    // robots.
    bool setRobots(const vector<Robot>& records);
    // Return the sensors grouped by the robot they are attached to.
    SensorAttachments getSensorAttachments() const;
    // Validate and rebuild the attachments before replacing the current ones.
    bool setSensors(const SensorAttachments& attachments);
    // Rebuild the missions and their queue after checking each record.
    bool setMissions(const vector<const Mission*>& records);
    // Change the pending order after checking that every scheduled mission appears once.
    bool setMissionQueue(const vector<string>& ids);
    // Replace the reading log only after all the supplied readings pass validation.
    bool setReadings(const vector<SensorReading>& records);
    // Return the undo histories for all robots with moves to undo.
    CommandHistories getUndoHistory() const;
    // Validate and replace the saved undo histories.
    bool setUndoHistory(const CommandHistories& records);
    // Return the redo histories for all robots with moves to redo.
    CommandHistories getReplayHistory() const;
    // Validate and replace the saved redo histories.
    bool setReplayHistory(const CommandHistories& records);

private:
    // Return the nonempty undo or redo histories for all robots.
    CommandHistories getHistories(const bool replay) const;
    // Replace the chosen histories after checking the saved sequences and positions.
    bool setHistories(const CommandHistories& records, const bool replay);
    unordered_map<string, Robot> robots;
    unordered_map<string, vector<unique_ptr<Sensor>>> sensors;
    unordered_map<string, unique_ptr<Mission>> missions;
    MissionQueue<string> missionQueue;
    unordered_map<string, CommandStack<Command>> undoHistory;
    unordered_map<string, CommandStack<Command>> replayHistory;
    vector<SensorReading> readings;
};

// Print the number of robots, missions, and sensor readings in the lab.
ostream& operator<<(ostream& output, const RoboticsLab& lab);

#endif
