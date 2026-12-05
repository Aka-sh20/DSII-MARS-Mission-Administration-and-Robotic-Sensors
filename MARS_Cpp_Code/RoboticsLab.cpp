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

#include "RoboticsLab.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <typeinfo>
#include <utility>
#include <unordered_set>

// Check whether the text includes at least one non-whitespace character.
static bool hasText(const string& text)
{
    istringstream input(text);
    string word;
    return bool(input >> word);
}

// Put the higher battery level first and use the robot ID to break a tie.
static bool higherBattery(const Robot& first, const Robot& second)
{
    if (first.getBatteryLevel() == second.getBatteryLevel())
    {
        return first.getId() < second.getId();
    }

    return first.getBatteryLevel() > second.getBatteryLevel();
}

// Put the mission with the lower ID first when sorting.
static bool lowerMissionId(const Mission* const first, const Mission* const second)
{
    return first->getId() < second->getId();
}

// Build an independent copy of the lab and its owned records.
RoboticsLab::RoboticsLab(const RoboticsLab& other)
    : robots(other.robots), undoHistory(other.undoHistory),
      replayHistory(other.replayHistory), readings(other.readings)
{
    // Rebuild the owned sensors through the same function the menu uses.
    auto entry = other.sensors.begin();
    while (entry != other.sensors.end())
    {
        size_t index = 0;
        while (index < entry->second.size())
        {
            const Sensor& sensor = *entry->second[index];
            if (!attachSensor(entry->first, sensor.getId(), sensor.getType()))
            {
                throw logic_error("Could not copy a lab sensor.");
            }
            ++index;
        }
        ++entry;
    }

    // Copy pending missions in queue order, then add the finished records.
    vector<const Mission*> toCopy = other.getMissionQueue();
    auto missionEntry = other.missions.begin();
    while (missionEntry != other.missions.end())
    {
        if (missionEntry->second->getStatus() != MissionStatus::Scheduled)
        {
            toCopy.push_back(missionEntry->second.get());
        }
        ++missionEntry;
    }

    size_t index = 0;
    while (index < toCopy.size())
    {
        const Mission& mission = *toCopy[index];
        if (!restoreMission(mission.getId(), mission.getRobotId(), mission.getType(),
                            mission.getTargetX(), mission.getTargetY(), mission.getStatus()))
        {
            throw logic_error("Could not copy a lab mission.");
        }
        ++index;
    }
}

// Replace this lab with an independent copy of another lab.
RoboticsLab& RoboticsLab::operator=(const RoboticsLab& other)
{
    if (this != &other)
    {
        RoboticsLab copy(other);
        swapContents(copy);
    }
    return *this;
}

// Add a robot if its ID and name are valid and the ID is available.
bool RoboticsLab::addRobot(const string& id, const string& name, const int x, const int y)
{
    if (id == "UNASSIGNED" || !hasText(id) || !hasText(name))
    {
        return false;
    }

    return this->robots.emplace(id, Robot(id, name, x, y)).second;
}

// Find a robot by ID and return nullptr if it does not exist.
const Robot* RoboticsLab::findRobot(const string& id) const
{
    auto entry = this->robots.find(id);
    if (entry == this->robots.end())
    {
        return nullptr;
    }

    return &entry->second;
}

// Return every robot whose name matches the search.
vector<Robot> RoboticsLab::findRobotsByName(const string& name) const
{
    vector<Robot> matches;
    auto entry = this->robots.begin();
    while (entry != this->robots.end())
    {
        if (entry->second.getName() == name)
        {
            matches.push_back(entry->second);
        }
        ++entry;
    }

    return matches;
}

// Return the robots sorted from highest to lowest battery level.
vector<Robot> RoboticsLab::robotsByBattery() const
{
    vector<Robot> ranked;
    auto entry = this->robots.begin();
    while (entry != this->robots.end())
    {
        ranked.push_back(entry->second);
        ++entry;
    }

    sort(ranked.begin(), ranked.end(), higherBattery);
    return ranked;
}

// Find the robot by ID and give it a valid new name.
bool RoboticsLab::renameRobot(const string& id, const string& name)
{
    auto entry = this->robots.find(id);
    return entry != this->robots.end() && entry->second.setName(name);
}

// Find the robot and update its battery level if the value is valid.
bool RoboticsLab::updateBattery(const string& id, const int battery)
{
    auto entry = this->robots.find(id);
    return entry != this->robots.end() && entry->second.setBatteryLevel(battery);
}

// Delete a robot and its related data if no mission still uses it.
bool RoboticsLab::deleteRobot(const string& id)
{
    if (findRobot(id) == nullptr)
    {
        return false;
    }

    auto mission = this->missions.begin();
    while (mission != this->missions.end())
    {
        if (mission->second->getRobotId() == id)
        {
            return false;
        }
        ++mission;
    }

    // Keep the other robots' readings in their original order.
    vector<SensorReading> keptReadings;
    size_t index = 0;
    while (index < this->readings.size())
    {
        if (this->readings[index].getRobotId() != id)
        {
            keptReadings.push_back(this->readings[index]);
        }
        ++index;
    }

    this->readings.swap(keptReadings);
    this->sensors.erase(id);
    this->undoHistory.erase(id);
    this->replayHistory.erase(id);
    this->robots.erase(id);
    return true;
}

// Create and attach the requested sensor to an existing robot.
bool RoboticsLab::attachSensor(const string& robotId, const string& sensorId, const string& type,
                               string* const errorMessage)
{
    if (findRobot(robotId) == nullptr)
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = "Robot ID '" + robotId + "' was not found. Enter an existing robot ID.";
        }
        return false;
    }

    if (!hasText(sensorId))
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = "Sensor ID cannot be blank. Enter a new ID, such as S104.";
        }
        return false;
    }

    string owner = findSensorOwner(sensorId);
    if (!owner.empty())
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = "Sensor ID '" + sensorId + "' is already attached to robot '" +
                            owner + "'. Choose a different sensor ID.";
        }
        return false;
    }

    unique_ptr<Sensor> sensor;
    if (type == "Distance")
    {
        sensor.reset(new DistanceSensor(sensorId));
    }
    else if (type == "Location")
    {
        sensor.reset(new LocationSensor(sensorId));
    }
    else if (type == "Battery")
    {
        sensor.reset(new BatterySensor(sensorId));
    }
    else
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = "Unknown sensor type '" + type + "'. Enter Distance, Location, or Battery.";
        }
        return false;
    }

    // Transfer ownership to the lab so the sensor is cleaned up automatically.
    this->sensors[robotId].push_back(move(sensor));
    if (errorMessage != nullptr)
    {
        errorMessage->clear();
    }
    return true;
}

// Return the robot ID that owns the sensor, or an empty string if none does.
string RoboticsLab::findSensorOwner(const string& sensorId) const
{
    auto entry = this->sensors.begin();
    while (entry != this->sensors.end())
    {
        size_t index = 0;
        while (index < entry->second.size())
        {
            if (entry->second[index]->getId() == sensorId)
            {
                return entry->first;
            }
            ++index;
        }
        ++entry;
    }
    return "";
}

// Remove the given sensor from the robot that owns it.
bool RoboticsLab::detachSensor(const string& robotId, const string& sensorId)
{
    auto entry = this->sensors.find(robotId);
    if (entry == this->sensors.end())
    {
        return false;
    }

    auto sensor = entry->second.begin();
    while (sensor != entry->second.end())
    {
        if ((*sensor)->getId() == sensorId)
        {
            entry->second.erase(sensor);
            if (entry->second.empty())
            {
                this->sensors.erase(entry);
            }
            return true;
        }
        ++sensor;
    }
    return false;
}

// Return the sensors currently attached to the given robot.
vector<const Sensor*> RoboticsLab::getSensors(const string& robotId) const
{
    vector<const Sensor*> result;
    auto entry = this->sensors.find(robotId);
    if (entry == this->sensors.end())
    {
        return result;
    }

    size_t index = 0;
    while (index < entry->second.size())
    {
        result.push_back(entry->second[index].get());
        ++index;
    }

    return result;
}

// Read each attached sensor and add the readings to the lab log.
bool RoboticsLab::collectReadings(const string& robotId)
{
    const Robot* robot = findRobot(robotId);
    vector<const Sensor*> attached = getSensors(robotId);
    if (robot == nullptr || attached.empty())
    {
        return false;
    }

    size_t index = 0;
    while (index < attached.size())
    {
        this->readings.push_back(attached[index]->read(*robot));
        ++index;
    }

    return true;
}

// Return the readings recorded for one robot.
vector<SensorReading> RoboticsLab::getReadings(const string& robotId) const
{
    vector<SensorReading> result;
    size_t index = 0;
    while (index < this->readings.size())
    {
        if (this->readings[index].getRobotId() == robotId)
        {
            result.push_back(this->readings[index]);
        }
        ++index;
    }

    return result;
}

// Create a scheduled mission and add it to the end of the queue.
bool RoboticsLab::scheduleMission(const string& id, const string& robotId, const string& type,
                                  const int x, const int y)
{
    return restoreMission(id, robotId, type, x, y, MissionStatus::Scheduled);
}

// Restore a saved mission and queue it only if its status is scheduled.
bool RoboticsLab::restoreMission(const string& id, const string& robotId, const string& type,
                                 const int x, const int y, const MissionStatus status)
{
    const bool isScheduled = status == MissionStatus::Scheduled;
    const bool isFinished = status == MissionStatus::Completed || status == MissionStatus::Canceled;
    if (!isScheduled && !isFinished)
    {
        return false;
    }

    if (!hasText(id) || findRobot(robotId) == nullptr || findMission(id) != nullptr)
    {
        return false;
    }

    unique_ptr<Mission> mission;
    if (type == "Survey")
    {
        mission.reset(new SurveyMission(id, robotId, x, y));
    }
    else if (type == "Delivery")
    {
        mission.reset(new DeliveryMission(id, robotId, x, y));
    }
    else
    {
        return false;
    }

    mission->setStatus(status);
    this->missions.emplace(id, move(mission));
    if (isFinished)
    {
        return true;
    }
    try
    {
        this->missionQueue.enqueue(id);
    }
    catch (...)
    {
        // Remove the record if the queue could not add its ID.
        this->missions.erase(id);
        throw;
    }

    return true;
}

// Find a mission by ID and return nullptr if it does not exist.
const Mission* RoboticsLab::findMission(const string& id) const
{
    auto entry = this->missions.find(id);
    if (entry == this->missions.end())
    {
        return nullptr;
    }

    return entry->second.get();
}

// Return the pending missions in the order they will run.
vector<const Mission*> RoboticsLab::getMissionQueue() const
{
    vector<const Mission*> result;
    vector<string> ids = this->missionQueue.getItems();
    size_t index = 0;
    while (index < ids.size())
    {
        result.push_back(findMission(ids[index]));
        ++index;
    }

    return result;
}

// Return all mission records sorted by their IDs.
vector<const Mission*> RoboticsLab::getMissions() const
{
    vector<const Mission*> result;
    auto entry = this->missions.begin();
    while (entry != this->missions.end())
    {
        result.push_back(entry->second.get());
        ++entry;
    }

    sort(result.begin(), result.end(), lowerMissionId);
    return result;
}

// Try to run the next mission and return a message about what happened.
string RoboticsLab::runNextMission()
{
    const string* nextId = this->missionQueue.front();
    if (nextId == nullptr)
    {
        return "The mission queue is empty.";
    }

    Mission& mission = *this->missions.at(*nextId);
    const string& robotId = mission.getRobotId();
    Robot& robot = this->robots.at(robotId);
    string message = mission.getId() + " completed.";

    if (!mission.run(robot, getSensors(robotId), this->readings))
    {
        string reason = mission.getType() == "Survey"
                      ? " has no sensors attached."
                      : " has too little battery for this delivery.";
        return mission.getId() + " is still queued. Robot " + robotId + reason;
    }

    mission.setStatus(MissionStatus::Completed);
    this->missionQueue.removeNext();

    // A mission moves the robot outside its manual move history.
    this->undoHistory.erase(robotId);
    this->replayHistory.erase(robotId);
    return message;
}

// Take a pending mission out of the queue and mark it canceled.
bool RoboticsLab::cancelMission(const string& id)
{
    auto entry = this->missions.find(id);
    if (entry == this->missions.end() || !this->missionQueue.cancel(id))
    {
        return false;
    }

    entry->second->setStatus(MissionStatus::Canceled);
    return true;
}

// Remove a mission record after it is completed or canceled.
bool RoboticsLab::deleteMission(const string& id)
{
    auto entry = this->missions.find(id);
    if (entry == this->missions.end() || entry->second->getStatus() == MissionStatus::Scheduled)
    {
        return false;
    }

    this->missions.erase(entry);
    return true;
}

// Move a robot, record the move for undo, and clear that robot's redo history.
bool RoboticsLab::moveRobot(const string& id, const int x, const int y)
{
    auto entry = this->robots.find(id);
    if (entry == this->robots.end())
    {
        return false;
    }

    Robot& robot = entry->second;
    Command command(robot, x, y);
    this->undoHistory[id].push(command);
    command.apply(robot);
    this->replayHistory.erase(id);
    return true;
}

// Go back one move and save it so the user can redo it.
bool RoboticsLab::undoMove(const string& id)
{
    auto history = this->undoHistory.find(id);
    if (history == this->undoHistory.end() || history->second.top() == nullptr)
    {
        return false;
    }

    const Command& command = *history->second.top();
    this->replayHistory[id].push(command);
    if (!command.undo(this->robots.at(id)))
    {
        this->replayHistory[id].pop();
        return false;
    }

    history->second.pop();
    return true;
}

// Redo the last undone move and put it back in the undo history.
bool RoboticsLab::replayMove(const string& id)
{
    auto history = this->replayHistory.find(id);
    if (history == this->replayHistory.end() || history->second.top() == nullptr)
    {
        return false;
    }

    const Command& command = *history->second.top();
    this->undoHistory[id].push(command);
    if (!command.apply(this->robots.at(id)))
    {
        this->undoHistory[id].pop();
        return false;
    }

    history->second.pop();
    return true;
}

// Add sample robots, sensors, and missions when the lab has no robots.
bool RoboticsLab::seedDemo()
{
    if (!this->robots.empty())
    {
        return false;
    }

    addRobot("R101", "Scout", 3, 4);
    updateBattery("R101", 85);
    addRobot("R102", "Carrier", 0, 0);
    updateBattery("R102", 70);
    attachSensor("R101", "S101", "Distance");
    attachSensor("R101", "S102", "Location");
    attachSensor("R101", "S103", "Battery");
    scheduleMission("M101", "R101", "Survey", 6, 8);
    scheduleMission("M103", "R101", "Survey", 7, 7);
    scheduleMission("M102", "R101", "Delivery", 9, 12);
    return true;
}

// Give read-only access to all saved sensor readings.
const vector<SensorReading>& RoboticsLab::getAllReadings() const
{
    return this->readings;
}

// Check a saved reading and add it back to the log if it is valid.
bool RoboticsLab::restoreReading(const SensorReading& reading)
{
    double first = reading.getFirstValue();
    double second = reading.getSecondValue();
    const string& type = reading.getType();

    // A log entry remains valid after its sensor is detached.
    const bool hasRobot = findRobot(reading.getRobotId()) != nullptr;
    const bool hasSensorId = hasText(reading.getSensorId());
    const bool hasFiniteValues = isfinite(first) && isfinite(second);
    const bool isLocation = type == "Location";
    const bool isValidDistance = type == "Distance" && first >= 0;
    const bool isValidBattery = type == "Battery" && first >= 0 && first <= 100;

    if (!hasRobot || !hasSensorId || !hasFiniteValues ||
        !(isLocation || isValidDistance || isValidBattery))
    {
        return false;
    }

    this->readings.push_back(reading);
    return true;
}

// Return the undo or redo history for one robot.
vector<Command> RoboticsLab::getCommandHistory(const string& id, const bool replay) const
{
    const auto& histories = replay ? this->replayHistory : this->undoHistory;
    auto entry = histories.find(id);
    if (entry == histories.end())
    {
        return vector<Command>();
    }
    return entry->second.getItems();
}

// Add a saved move to the right history if it fits the other moves.
bool RoboticsLab::restoreCommand(const Command& command, const bool replay)
{
    const string& id = command.getRobotId();
    if (findRobot(id) == nullptr)
    {
        return false;
    }

    auto& histories = replay ? this->replayHistory : this->undoHistory;
    CommandStack<Command>& history = histories[id];
    const Command* previous = history.top();
    if (previous != nullptr)
    {
        if (replay && (command.getNewX() != previous->getOldX() ||
                       command.getNewY() != previous->getOldY()))
        {
            return false;
        }
        if (!replay && (command.getOldX() != previous->getNewX() ||
                        command.getOldY() != previous->getNewY()))
        {
            return false;
        }
    }

    history.push(command);
    return true;
}

// Check that the saved history agrees with the robots' current positions.
bool RoboticsLab::commandHistoryMatchesRobots() const
{
    auto robot = this->robots.begin();
    while (robot != this->robots.end())
    {
        auto undo = this->undoHistory.find(robot->first);
        auto replay = this->replayHistory.find(robot->first);
        if (undo != this->undoHistory.end() && undo->second.top() != nullptr)
        {
            const Command* command = undo->second.top();
            if (command->getNewX() != robot->second.getX() ||
                command->getNewY() != robot->second.getY())
            {
                return false;
            }
        }
        if (replay != this->replayHistory.end() && replay->second.top() != nullptr)
        {
            const Command* command = replay->second.top();
            if (command->getOldX() != robot->second.getX() ||
                command->getOldY() != robot->second.getY())
            {
                return false;
            }
        }
        ++robot;
    }
    return true;
}

// Exchange all lab records and histories with another lab.
void RoboticsLab::swapContents(RoboticsLab& other)
{
    this->robots.swap(other.robots);
    this->sensors.swap(other.sensors);
    this->missions.swap(other.missions);
    this->missionQueue.swapWith(other.missionQueue);
    this->undoHistory.swap(other.undoHistory);
    this->replayHistory.swap(other.replayHistory);
    this->readings.swap(other.readings);
}

// Return a copy of all robot records.
vector<Robot> RoboticsLab::getRobots() const
{
    vector<Robot> records;
    auto robot = this->robots.begin();
    while (robot != this->robots.end())
    {
        records.push_back(robot->second);
        ++robot;
    }
    return records;
}

// Validate new robot records and check that existing records still refer to valid robots.
bool RoboticsLab::setRobots(const vector<Robot>& records)
{
    RoboticsLab replacement;
    size_t index = 0;
    while (index < records.size())
    {
        const Robot& robot = records[index];
        if (robot.getId().find_first_of("\r\n") != string::npos ||
            robot.getName().find_first_of("\r\n") != string::npos ||
            !replacement.addRobot(robot.getId(), robot.getName(), robot.getX(), robot.getY()) ||
            !replacement.updateBattery(robot.getId(), robot.getBatteryLevel()))
        {
            return false;
        }
        ++index;
    }

    // A replacement robot list must still support every linked record.
    if (!replacement.setSensors(getSensorAttachments()) ||
        !replacement.setMissions(getMissions()) ||
        !replacement.setMissionQueue(this->missionQueue.getItems()) ||
        !replacement.setReadings(this->readings) ||
        !replacement.setUndoHistory(getUndoHistory()) ||
        !replacement.setReplayHistory(getReplayHistory()))
    {
        return false;
    }

    this->robots.swap(replacement.robots);
    return true;
}

// Return the sensors grouped by the robot they are attached to.
RoboticsLab::SensorAttachments RoboticsLab::getSensorAttachments() const
{
    SensorAttachments attachments;
    auto entry = this->sensors.begin();
    while (entry != this->sensors.end())
    {
        attachments.emplace(entry->first, getSensors(entry->first));
        ++entry;
    }
    return attachments;
}

// Validate and rebuild the attachments before replacing the current ones.
bool RoboticsLab::setSensors(const SensorAttachments& attachments)
{
    RoboticsLab replacement;
    replacement.robots = this->robots;
    auto attachment = attachments.begin();
    while (attachment != attachments.end())
    {
        if (replacement.findRobot(attachment->first) == nullptr)
        {
            return false;
        }

        size_t index = 0;
        while (index < attachment->second.size())
        {
            const Sensor* sensor = attachment->second[index];
            if (sensor == nullptr || sensor->getId().find_first_of("\r\n") != string::npos ||
                !replacement.attachSensor(attachment->first, sensor->getId(), sensor->getType()) ||
                typeid(*sensor) != typeid(*replacement.sensors.at(attachment->first).back()))
            {
                return false;
            }
            ++index;
        }
        ++attachment;
    }

    this->sensors.swap(replacement.sensors);
    return true;
}

// Rebuild the missions and their queue after checking each record.
bool RoboticsLab::setMissions(const vector<const Mission*>& records)
{
    RoboticsLab replacement;
    replacement.robots = this->robots;
    size_t index = 0;
    while (index < records.size())
    {
        const Mission* mission = records[index];
        if (mission == nullptr || mission->getId().find_first_of("\r\n") != string::npos ||
            !replacement.restoreMission(mission->getId(), mission->getRobotId(), mission->getType(),
                                        mission->getTargetX(), mission->getTargetY(), mission->getStatus()) ||
            typeid(*mission) != typeid(*replacement.findMission(mission->getId())))
        {
            return false;
        }
        ++index;
    }

    this->missions.swap(replacement.missions);
    this->missionQueue.swapWith(replacement.missionQueue);
    return true;
}

// Change the pending order after checking that every scheduled mission appears once.
bool RoboticsLab::setMissionQueue(const vector<string>& ids)
{
    if (ids.size() != this->missionQueue.getItems().size())
    {
        return false;
    }

    unordered_set<string> used;
    size_t index = 0;
    while (index < ids.size())
    {
        const Mission* mission = findMission(ids[index]);
        if (mission == nullptr || mission->getStatus() != MissionStatus::Scheduled ||
            !used.insert(ids[index]).second)
        {
            return false;
        }
        ++index;
    }

    this->missionQueue.setItems(ids);
    return true;
}

// Replace the reading log only after all the supplied readings pass validation.
bool RoboticsLab::setReadings(const vector<SensorReading>& records)
{
    RoboticsLab replacement;
    replacement.robots = this->robots;
    size_t index = 0;
    while (index < records.size())
    {
        if (records[index].getSensorId().find_first_of("\r\n") != string::npos ||
            !replacement.restoreReading(records[index]))
        {
            return false;
        }
        ++index;
    }

    this->readings.swap(replacement.readings);
    return true;
}

// Return the nonempty undo or redo histories for all robots.
RoboticsLab::CommandHistories RoboticsLab::getHistories(const bool replay) const
{
    CommandHistories result;
    const auto& histories = replay ? this->replayHistory : this->undoHistory;
    auto entry = histories.begin();
    while (entry != histories.end())
    {
        if (entry->second.top() != nullptr)
        {
            result.emplace(entry->first, entry->second.getItems());
        }
        ++entry;
    }
    return result;
}

// Replace the chosen histories after checking the saved sequences and positions.
bool RoboticsLab::setHistories(const CommandHistories& records, const bool replay)
{
    RoboticsLab replacement;
    replacement.robots = this->robots;
    auto record = records.begin();
    while (record != records.end())
    {
        if (replacement.findRobot(record->first) == nullptr)
        {
            return false;
        }

        // Histories are passed top first. Restore them from the bottom up.
        size_t index = record->second.size();
        while (index > 0)
        {
            --index;
            const Command& command = record->second[index];
            if (command.getRobotId() != record->first || !replacement.restoreCommand(command, replay))
            {
                return false;
            }
        }
        ++record;
    }

    if (!replacement.commandHistoryMatchesRobots())
    {
        return false;
    }

    auto& current = replay ? this->replayHistory : this->undoHistory;
    auto& validated = replay ? replacement.replayHistory : replacement.undoHistory;
    current.swap(validated);
    return true;
}

// Return the undo histories for all robots with moves to undo.
RoboticsLab::CommandHistories RoboticsLab::getUndoHistory() const
{
    return getHistories(false);
}

// Validate and replace the saved undo histories.
bool RoboticsLab::setUndoHistory(const CommandHistories& records)
{
    return setHistories(records, false);
}

// Return the redo histories for all robots with moves to redo.
RoboticsLab::CommandHistories RoboticsLab::getReplayHistory() const
{
    return getHistories(true);
}

// Validate and replace the saved redo histories.
bool RoboticsLab::setReplayHistory(const CommandHistories& records)
{
    return setHistories(records, true);
}

// Print the number of robots, missions, and sensor readings in the lab.
ostream& operator<<(ostream& output, const RoboticsLab& lab)
{
    output << "Robots: " << lab.getRobots().size() << " | Missions: " << lab.getMissions().size()
           << " | Readings: " << lab.getAllReadings().size();
    return output;
}
