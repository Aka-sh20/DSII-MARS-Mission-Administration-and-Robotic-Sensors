#include "RoboticsLab.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <utility>

static bool hasText(const string& text)
{
    istringstream input(text);
    string word;
    return bool(input >> word);
}

static bool higherBattery(const Robot& first, const Robot& second)
{
    if (first.getBatteryLevel() == second.getBatteryLevel())
    {
        return first.getId() < second.getId();
    }

    return first.getBatteryLevel() > second.getBatteryLevel();
}

static bool lowerMissionId(const Mission* first, const Mission* second)
{
    return first->getId() < second->getId();
}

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

RoboticsLab& RoboticsLab::operator=(const RoboticsLab& other)
{
    if (this != &other)
    {
        RoboticsLab copy(other);
        swapContents(copy);
    }
    return *this;
}

bool RoboticsLab::addRobot(const string& id, const string& name, int x, int y)
{
    if (id == "UNASSIGNED" || !hasText(id) || !hasText(name))
    {
        return false;
    }

    return robots.emplace(id, Robot(id, name, x, y)).second;
}

const Robot* RoboticsLab::findRobot(const string& id) const
{
    auto entry = robots.find(id);
    if (entry == robots.end())
    {
        return nullptr;
    }

    return &entry->second;
}

vector<Robot> RoboticsLab::findRobotsByName(const string& name) const
{
    vector<Robot> matches;
    auto entry = robots.begin();
    while (entry != robots.end())
    {
        if (entry->second.getName() == name)
        {
            matches.push_back(entry->second);
        }
        ++entry;
    }

    return matches;
}

vector<Robot> RoboticsLab::robotsByBattery() const
{
    vector<Robot> ranked;
    auto entry = robots.begin();
    while (entry != robots.end())
    {
        ranked.push_back(entry->second);
        ++entry;
    }

    sort(ranked.begin(), ranked.end(), higherBattery);
    return ranked;
}

bool RoboticsLab::renameRobot(const string& id, const string& name)
{
    auto entry = robots.find(id);
    return entry != robots.end() && entry->second.setName(name);
}

bool RoboticsLab::updateBattery(const string& id, int battery)
{
    auto entry = robots.find(id);
    return entry != robots.end() && entry->second.setBatteryLevel(battery);
}

bool RoboticsLab::deleteRobot(const string& id)
{
    if (findRobot(id) == nullptr)
    {
        return false;
    }

    auto mission = missions.begin();
    while (mission != missions.end())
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
    while (index < readings.size())
    {
        if (readings[index].getRobotId() != id)
        {
            keptReadings.push_back(readings[index]);
        }
        ++index;
    }

    readings.swap(keptReadings);
    sensors.erase(id);
    undoHistory.erase(id);
    replayHistory.erase(id);
    robots.erase(id);
    return true;
}

bool RoboticsLab::attachSensor(const string& robotId, const string& sensorId, const string& type,
                               string* errorMessage)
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
    sensors[robotId].push_back(move(sensor));
    if (errorMessage != nullptr)
    {
        errorMessage->clear();
    }
    return true;
}

string RoboticsLab::findSensorOwner(const string& sensorId) const
{
    auto entry = sensors.begin();
    while (entry != sensors.end())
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

bool RoboticsLab::detachSensor(const string& robotId, const string& sensorId)
{
    auto entry = sensors.find(robotId);
    if (entry == sensors.end())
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
                sensors.erase(entry);
            }
            return true;
        }
        ++sensor;
    }
    return false;
}

vector<const Sensor*> RoboticsLab::getSensors(const string& robotId) const
{
    vector<const Sensor*> result;
    auto entry = sensors.find(robotId);
    if (entry == sensors.end())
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
        readings.push_back(attached[index]->read(*robot));
        ++index;
    }

    return true;
}

vector<SensorReading> RoboticsLab::getReadings(const string& robotId) const
{
    vector<SensorReading> result;
    size_t index = 0;
    while (index < readings.size())
    {
        if (readings[index].getRobotId() == robotId)
        {
            result.push_back(readings[index]);
        }
        ++index;
    }

    return result;
}

bool RoboticsLab::scheduleMission(const string& id, const string& robotId, const string& type,
                                  int x, int y)
{
    return restoreMission(id, robotId, type, x, y, MissionStatus::Scheduled);
}

bool RoboticsLab::restoreMission(const string& id, const string& robotId, const string& type,
                                 int x, int y, MissionStatus status)
{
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
    missions.emplace(id, move(mission));
    if (status != MissionStatus::Scheduled)
    {
        return true;
    }
    try
    {
        missionQueue.enqueue(id);
    }
    catch (...)
    {
        // Remove the record if the queue could not add its ID.
        missions.erase(id);
        throw;
    }

    return true;
}

const Mission* RoboticsLab::findMission(const string& id) const
{
    auto entry = missions.find(id);
    if (entry == missions.end())
    {
        return nullptr;
    }

    return entry->second.get();
}

vector<const Mission*> RoboticsLab::getMissionQueue() const
{
    vector<const Mission*> result;
    vector<string> ids = missionQueue.getItems();
    size_t index = 0;
    while (index < ids.size())
    {
        result.push_back(findMission(ids[index]));
        ++index;
    }

    return result;
}

vector<const Mission*> RoboticsLab::getMissions() const
{
    vector<const Mission*> result;
    auto entry = missions.begin();
    while (entry != missions.end())
    {
        result.push_back(entry->second.get());
        ++entry;
    }

    sort(result.begin(), result.end(), lowerMissionId);
    return result;
}

string RoboticsLab::runNextMission()
{
    const string* nextId = missionQueue.front();
    if (nextId == nullptr)
    {
        return "The mission queue is empty.";
    }

    Mission& mission = *missions.at(*nextId);
    const string& robotId = mission.getRobotId();
    Robot& robot = robots.at(robotId);
    string message = mission.getId() + " completed.";

    if (!mission.run(robot, getSensors(robotId), readings))
    {
        string reason = mission.getType() == "Survey"
                      ? " has no sensors attached."
                      : " has too little battery for this delivery.";
        return mission.getId() + " is still queued. Robot " + robotId + reason;
    }

    mission.setStatus(MissionStatus::Completed);
    missionQueue.removeNext();

    // A mission moves the robot outside its manual move history.
    undoHistory.erase(robotId);
    replayHistory.erase(robotId);
    return message;
}

bool RoboticsLab::cancelMission(const string& id)
{
    auto entry = missions.find(id);
    if (entry == missions.end() || !missionQueue.cancel(id))
    {
        return false;
    }

    entry->second->setStatus(MissionStatus::Canceled);
    return true;
}

bool RoboticsLab::deleteMission(const string& id)
{
    auto entry = missions.find(id);
    if (entry == missions.end() || entry->second->getStatus() == MissionStatus::Scheduled)
    {
        return false;
    }

    missions.erase(entry);
    return true;
}

bool RoboticsLab::moveRobot(const string& id, int x, int y)
{
    auto entry = robots.find(id);
    if (entry == robots.end())
    {
        return false;
    }

    Robot& robot = entry->second;
    Command command(robot, x, y);
    undoHistory[id].push(command);
    command.apply(robot);
    replayHistory.erase(id);
    return true;
}

bool RoboticsLab::undoMove(const string& id)
{
    auto history = undoHistory.find(id);
    if (history == undoHistory.end() || history->second.top() == nullptr)
    {
        return false;
    }

    const Command& command = *history->second.top();
    replayHistory[id].push(command);
    if (!command.undo(robots.at(id)))
    {
        replayHistory[id].pop();
        return false;
    }

    history->second.pop();
    return true;
}

bool RoboticsLab::replayMove(const string& id)
{
    auto history = replayHistory.find(id);
    if (history == replayHistory.end() || history->second.top() == nullptr)
    {
        return false;
    }

    const Command& command = *history->second.top();
    undoHistory[id].push(command);
    if (!command.apply(robots.at(id)))
    {
        undoHistory[id].pop();
        return false;
    }

    history->second.pop();
    return true;
}

bool RoboticsLab::seedDemo()
{
    if (!robots.empty())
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

const vector<SensorReading>& RoboticsLab::getAllReadings() const
{
    return readings;
}

bool RoboticsLab::restoreReading(const SensorReading& reading)
{
    double first = reading.getFirstValue();
    double second = reading.getSecondValue();
    const string& type = reading.getType();

    // A log entry remains valid after its sensor is detached.
    if (findRobot(reading.getRobotId()) == nullptr || !hasText(reading.getSensorId()) ||
        !isfinite(first) || !isfinite(second) ||
        (type != "Battery" && type != "Distance" && type != "Location") ||
        (type == "Battery" && (first < 0 || first > 100)) ||
        (type == "Distance" && first < 0))
    {
        return false;
    }

    readings.push_back(reading);
    return true;
}

vector<Command> RoboticsLab::getCommandHistory(const string& id, bool replay) const
{
    const auto& histories = replay ? replayHistory : undoHistory;
    auto entry = histories.find(id);
    if (entry == histories.end())
    {
        return vector<Command>();
    }
    return entry->second.getItems();
}

bool RoboticsLab::restoreCommand(const Command& command, bool replay)
{
    const string& id = command.getRobotId();
    if (findRobot(id) == nullptr)
    {
        return false;
    }

    auto& histories = replay ? replayHistory : undoHistory;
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

bool RoboticsLab::commandHistoryMatchesRobots() const
{
    auto robot = robots.begin();
    while (robot != robots.end())
    {
        auto undo = undoHistory.find(robot->first);
        auto replay = replayHistory.find(robot->first);
        if (undo != undoHistory.end() && undo->second.top() != nullptr)
        {
            const Command* command = undo->second.top();
            if (command->getNewX() != robot->second.getX() ||
                command->getNewY() != robot->second.getY())
            {
                return false;
            }
        }
        if (replay != replayHistory.end() && replay->second.top() != nullptr)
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

void RoboticsLab::swapContents(RoboticsLab& other)
{
    robots.swap(other.robots);
    sensors.swap(other.sensors);
    missions.swap(other.missions);
    missionQueue.swapWith(other.missionQueue);
    undoHistory.swap(other.undoHistory);
    replayHistory.swap(other.replayHistory);
    readings.swap(other.readings);
}
