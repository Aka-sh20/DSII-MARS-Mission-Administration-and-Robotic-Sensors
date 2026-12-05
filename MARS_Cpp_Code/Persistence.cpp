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

#include "Persistence.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <unistd.h>

using namespace std;

static const char* savePath = "lab_data.txt";
static const char* backupPath = "lab_backup.txt";
static const char* fileHeader = "ROBOTICS_LAB 1";

// Write one text field on its own line and reject embedded line breaks.
static void writeText(ostream& output, const string& text)
{
    if (text.find('\n') != string::npos)
    {
        throw runtime_error("A text field contains a line break.");
    }
    output << text << '\n';
}

// Write a mission record in the format used by the save file.
static void writeMission(ostream& output, const Mission& mission)
{
    output << "MISSION\n";
    writeText(output, mission.getId());
    writeText(output, mission.getRobotId());
    output << mission.getType() << '\n' << mission.getStatusText() << '\n'
           << mission.getTargetX() << ' ' << mission.getTargetY() << '\n';
}

// Write moves from oldest in the stack to newest so loading rebuilds the stack correctly.
static void writeHistory(ostream& output, const vector<Command>& history, const string& label)
{
    // The stack returns its top first. Save the bottom first so loading can push in order.
    size_t index = history.size();
    while (index > 0)
    {
        --index;
        const Command& command = history[index];
        output << label << '\n';
        writeText(output, command.getRobotId());
        output << command.getOldX() << ' ' << command.getOldY() << ' '
               << command.getNewX() << ' ' << command.getNewY() << '\n';
    }
}

// Write the lab records in the order the loader expects.
static void writeLab(ostream& output, const RoboticsLab& lab)
{
    output << fileHeader << '\n' << setprecision(numeric_limits<double>::max_digits10);
    vector<Robot> robots = lab.robotsByBattery();
    size_t index = 0;

    while (index < robots.size())
    {
        const Robot& robot = robots[index];
        output << "ROBOT\n";
        writeText(output, robot.getId());
        writeText(output, robot.getName());
        output << robot.getX() << ' ' << robot.getY() << ' ' << robot.getBatteryLevel() << '\n';

        vector<const Sensor*> sensors = lab.getSensors(robot.getId());
        size_t sensorIndex = 0;
        while (sensorIndex < sensors.size())
        {
            const Sensor& sensor = *sensors[sensorIndex];
            output << "SENSOR\n";
            writeText(output, robot.getId());
            writeText(output, sensor.getId());
            output << sensor.getType() << '\n';
            ++sensorIndex;
        }

        writeHistory(output, lab.getCommandHistory(robot.getId(), false), "UNDO");
        writeHistory(output, lab.getCommandHistory(robot.getId(), true), "REPLAY");
        ++index;
    }

    vector<const Mission*> queued = lab.getMissionQueue();
    index = 0;
    while (index < queued.size())
    {
        writeMission(output, *queued[index]);
        ++index;
    }

    vector<const Mission*> missions = lab.getMissions();
    index = 0;
    while (index < missions.size())
    {
        if (missions[index]->getStatus() != MissionStatus::Scheduled)
        {
            writeMission(output, *missions[index]);
        }
        ++index;
    }

    const vector<SensorReading>& readings = lab.getAllReadings();
    index = 0;
    while (index < readings.size())
    {
        const SensorReading& reading = readings[index];
        output << "READING\n";
        writeText(output, reading.getRobotId());
        writeText(output, reading.getSensorId());
        output << reading.getType() << '\n'
               << reading.getFirstValue() << ' ' << reading.getSecondValue() << '\n';
        ++index;
    }

    output << "END\n";
}

// Write to a temporary file first and replace the target file only after the write
// succeeds.
static void saveFile(const string& path, const RoboticsLab& lab)
{
    // The temporary file stays beside the save file, with its own unique name.
    string tempPattern = path + ".tmp.XXXXXX";
    vector<char> tempName(tempPattern.begin(), tempPattern.end());
    tempName.push_back('\0');
    int tempFile = mkstemp(tempName.data());

    if (tempFile == -1)
    {
        throw runtime_error("Could not create a temporary file.");
    }

    try
    {
        if (close(tempFile) != 0)
        {
            throw runtime_error("Could not close the temporary file.");
        }

        ofstream output(tempName.data(), ios::binary);
        if (!output)
        {
            throw runtime_error("Could not open the temporary file.");
        }

        writeLab(output, lab);
        output.close();
        if (!output)
        {
            throw runtime_error("Could not write the whole file.");
        }

        // Replace the old file only after the new one has been written successfully.
        if (rename(tempName.data(), path.c_str()) != 0)
        {
            throw runtime_error("Could not replace the destination file.");
        }
    }
    catch (...)
    {
        remove(tempName.data());
        throw;
    }
}

// Read the next saved line and report an error if the file ends early.
static string readLine(istream& input)
{
    string line;
    if (!getline(input, line))
    {
        throw runtime_error("The file ended before the last record was complete.");
    }
    return line;
}

// Check that there is no extra text after the expected values.
static bool noExtraValues(istream& input)
{
    char extra;
    return !(input >> extra);
}

// Convert saved status text to a mission status.
static MissionStatus readStatus(istream& input)
{
    string status = readLine(input);
    if (status == "Scheduled")
    {
        return MissionStatus::Scheduled;
    }
    if (status == "Completed")
    {
        return MissionStatus::Completed;
    }
    if (status == "Canceled")
    {
        return MissionStatus::Canceled;
    }
    throw runtime_error("Unknown mission status.");
}

// Read and validate one saved record, then add it to the lab being loaded.
static void readRecord(const string& record, istream& input, RoboticsLab& lab)
{
    if (record == "ROBOT")
    {
        string id = readLine(input);
        string name = readLine(input);
        istringstream values(readLine(input));
        int x, y, battery;
        if (!(values >> x >> y >> battery) || !noExtraValues(values) ||
            !lab.addRobot(id, name, x, y) || !lab.updateBattery(id, battery))
        {
            throw runtime_error("Invalid or duplicate robot record.");
        }
    }
    else if (record == "SENSOR")
    {
        string robotId = readLine(input);
        string sensorId = readLine(input);
        string type = readLine(input);
        if (!lab.attachSensor(robotId, sensorId, type))
        {
            throw runtime_error("Invalid or duplicate sensor record.");
        }
    }
    else if (record == "MISSION")
    {
        string id = readLine(input);
        string robotId = readLine(input);
        string type = readLine(input);
        MissionStatus status = readStatus(input);
        istringstream values(readLine(input));
        int x, y;
        if (!(values >> x >> y) || !noExtraValues(values) ||
            !lab.restoreMission(id, robotId, type, x, y, status))
        {
            throw runtime_error("Invalid or duplicate mission record.");
        }
    }
    else if (record == "READING")
    {
        string robotId = readLine(input);
        string sensorId = readLine(input);
        string type = readLine(input);
        istringstream values(readLine(input));
        double first, second;
        if (!(values >> first >> second) || !noExtraValues(values) ||
            !lab.restoreReading(SensorReading(robotId, sensorId, type, first, second)))
        {
            throw runtime_error("Invalid sensor reading.");
        }
    }
    else if (record == "UNDO" || record == "REPLAY")
    {
        string id = readLine(input);
        istringstream values(readLine(input));
        int oldX, oldY, newX, newY;
        if (!(values >> oldX >> oldY >> newX >> newY) || !noExtraValues(values) ||
            !lab.restoreCommand(Command(id, oldX, oldY, newX, newY), record == "REPLAY"))
        {
            throw runtime_error("Invalid command history.");
        }
    }
    else
    {
        throw runtime_error("Unknown record type.");
    }
}

// Set the starting file status and allow saving.
Persistence::Persistence() : status("No file operation yet."), canSave(true)
{
}

// Read and check the save file before replacing the current lab.
bool Persistence::load(RoboticsLab& lab)
{
    try
    {
        errno = 0;
        ifstream input(savePath, ios::binary);
        if (!input && errno == ENOENT)
        {
            setSaveAllowed(true);
            setStatus("No lab_data.txt found. Current records kept.");
            return false;
        }
        if (!input)
        {
            throw runtime_error("Could not open lab_data.txt.");
        }
        if (readLine(input) != fileHeader)
        {
            throw runtime_error("Unsupported save file format.");
        }

        // Only replace the open lab after the full file has been checked.
        RoboticsLab loaded;
        string record = readLine(input);
        while (record != "END")
        {
            readRecord(record, input, loaded);
            record = readLine(input);
        }

        string extra;
        if (getline(input, extra) || input.bad())
        {
            throw runtime_error("Unexpected data after the last record.");
        }
        if (!loaded.commandHistoryMatchesRobots())
        {
            throw runtime_error("Saved command history does not match robot positions.");
        }

        lab.swapContents(loaded);
        setSaveAllowed(true);
        setStatus("Loaded lab_data.txt.");
        return true;
    }
    catch (const exception& error)
    {
        setSaveAllowed(false);
        setStatus(string("Load failed. Current records kept. ") + error.what());
        return false;
    }
}

// Save the current lab when saving is allowed and record the result.
bool Persistence::save(const RoboticsLab& lab)
{
    if (!this->canSave)
    {
        setStatus("Save skipped to protect lab_data.txt after a load error. "
                 "You can export a backup or restore the save file and reload.");
        return false;
    }

    try
    {
        saveFile(savePath, lab);
        setStatus("Saved lab_data.txt.");
        return true;
    }
    catch (const exception& error)
    {
        setStatus(string("Save failed. ") + error.what());
        return false;
    }
}

// Write a separate backup file and record the result.
bool Persistence::backup(const RoboticsLab& lab)
{
    try
    {
        saveFile(backupPath, lab);
        setStatus("Backup exported to lab_backup.txt.");
        return true;
    }
    catch (const exception& error)
    {
        setStatus(string("Backup failed. ") + error.what());
        return false;
    }
}

// Return the message from the last file action.
const string& Persistence::getStatus() const
{
    return this->status;
}

// Check whether the main save file can be written.
bool Persistence::isSaveAllowed() const
{
    return this->canSave;
}

// Store a new message about a file action.
void Persistence::setStatus(const string& newStatus)
{
    this->status = newStatus;
}

// Turn saving to the main file on or off.
void Persistence::setSaveAllowed(const bool allowed)
{
    this->canSave = allowed;
}

// Print the current file status message.
ostream& operator<<(ostream& output, const Persistence& files)
{
    output << files.getStatus();
    return output;
}
