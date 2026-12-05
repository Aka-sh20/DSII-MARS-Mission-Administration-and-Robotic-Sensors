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

#include "Menu.h"
#include "Benchmark.h"

#include <cstddef>
#include <iostream>
#include <sstream>

using namespace std;

// Show a prompt and read one full line from the keyboard.
static bool readText(const string& prompt, string& text)
{
    cout << prompt;
    return bool(getline(cin, text));
}

// Keep asking for a whole number and allow a blank line when going back is allowed.
static bool readNumber(const string& prompt, int& number, const bool allowBack = false)
{
    string line;
    while (readText(prompt, line))
    {
        if (allowBack && line.empty())
        {
            return false;
        }
        istringstream input(line);
        char extra;

        if ((input >> number) && !(input >> extra))
        {
            return true;
        }

        cout << "Please enter one whole number.\n";
    }

    return false;
}

// Read a menu choice and check that it is in range.
static bool readChoice(const int lastOption, int& choice)
{
    string prompt = "Enter your choice (0-" + to_string(lastOption) + "): ";
    while (readNumber(prompt, choice))
    {
        if (choice >= 0 && choice <= lastOption)
        {
            return true;
        }
        cout << "Choose a number from 0 to " << lastOption << ".\n";
    }
    return false;
}

// Print a centered menu title between divider lines.
static void showMenuTitle(const string& title)
{
    cout << "\n------------------------------\n";
    cout << string((30 - title.size()) / 2, ' ') << title << '\n';
    cout << "------------------------------\n";
}

// Check whether the input contains something besides whitespace.
static bool hasText(const string& text)
{
    return text.find_first_not_of(" \t\r\n\f\v") != string::npos;
}

// Read an ID and check whether it should be new or already in the lab.
static bool readRobotId(const RoboticsLab& lab, string& id, const bool newRobot = false)
{
    while (readText("Robot ID (Enter to go back): ", id) && !id.empty())
    {
        if (!hasText(id))
        {
            cout << "Robot ID cannot be blank.\n";
        }
        else if (newRobot && id == "UNASSIGNED")
        {
            cout << "UNASSIGNED is reserved. Enter a different robot ID.\n";
        }
        else if (newRobot && lab.findRobot(id) != nullptr)
        {
            cout << "Robot ID " << id << " is already in use. Enter a different robot ID.\n";
        }
        else if (!newRobot && lab.findRobot(id) == nullptr)
        {
            cout << "Robot ID " << id << " was not found. Enter an existing robot ID.\n";
        }
        else
        {
            return true;
        }
    }
    return false;
}

// Ask for a name until the user enters a valid one or goes back.
static bool readName(const string& prompt, string& name)
{
    while (readText(prompt, name) && !name.empty())
    {
        if (hasText(name))
        {
            return true;
        }
        cout << "Name cannot be blank. Enter a name.\n";
    }
    return false;
}

// Ask for a battery level from 0 to 100.
static bool readBattery(int& battery)
{
    while (readNumber("Battery (0-100, Enter to go back): ", battery, true))
    {
        if (battery >= 0 && battery <= 100)
        {
            return true;
        }
        cout << "Battery must be between 0 and 100.\n";
    }
    return false;
}

// Read a nonblank mission ID that is not already in use.
static bool readNewMissionId(const RoboticsLab& lab, string& id)
{
    while (readText("Mission ID (Enter to go back): ", id) && !id.empty())
    {
        if (!hasText(id))
        {
            cout << "Mission ID cannot be blank.\n";
        }
        else if (lab.findMission(id) != nullptr)
        {
            cout << "Mission ID " << id << " is already in use. Enter a different mission ID.\n";
        }
        else
        {
            return true;
        }
    }
    return false;
}

// Read a nonblank sensor ID that is not already attached to a robot.
static bool readNewSensorId(const RoboticsLab& lab, string& id)
{
    while (readText("Sensor ID (Enter to go back): ", id) && !id.empty())
    {
        if (!hasText(id))
        {
            cout << "Sensor ID cannot be blank.\n";
            continue;
        }

        string owner = lab.findSensorOwner(id);
        if (owner.empty())
        {
            return true;
        }
        cout << "Sensor ID " << id << " is already attached to robot " << owner
             << ". Enter a different sensor ID.\n";
    }
    return false;
}

// Ask the user to pick one of the listed types.
static bool readType(string& type, const string& first, const string& second,
                     const string& third = "")
{
    string choices = first + ", " + second;
    if (!third.empty())
    {
        choices += ", " + third;
    }
    while (readText("Type (" + choices + ", Enter to go back): ", type) && !type.empty())
    {
        if (type == first || type == second || type == third)
        {
            return true;
        }
        cout << "Unknown type. Enter one of these: " << choices << ".\n";
    }
    return false;
}

// Show each robot with its current battery level.
static void showRobots(const vector<Robot>& robots)
{
    if (robots.empty())
    {
        cout << "No robots found.\n";
    }

    size_t index = 0;
    while (index < robots.size())
    {
        cout << robots[index] << " | Battery: " << robots[index].getBatteryLevel() << "%\n";
        ++index;
    }
}

// Print one mission using its output operator.
static void showMission(const Mission& mission)
{
    cout << mission << '\n';
}

// Print the missions in the order they were given.
static void showMissions(const vector<const Mission*>& missions)
{
    if (missions.empty())
    {
        cout << "No missions to show.\n";
    }

    size_t index = 0;
    while (index < missions.size())
    {
        showMission(*missions[index]);
        ++index;
    }
}

// Handle menu choices for adding, finding, changing, and deleting robots.
static void robotMenu(RoboticsLab& lab)
{
    int choice;
    while (true)
    {
        showMenuTitle("ROBOTS");
        cout << "  1. Add robot\n  2. Find robot by ID\n  3. Find robots by name\n"
             << "  4. List robots\n  5. Rename robot\n  6. Update battery\n"
             << "  7. Delete robot\n\n  0. Back\n\n";
        if (!readChoice(7, choice) || choice == 0)
        {
            return;
        }

        string id;
        string name;
        int x;
        int y;
        int battery;

        switch (choice)
        {
            case 1:
                if (readRobotId(lab, id, true) && readName("Name (Enter to go back): ", name) &&
                    readNumber("Start X (Enter to go back): ", x, true) &&
                    readNumber("Start Y (Enter to go back): ", y, true))
                {
                    cout << (lab.addRobot(id, name, x, y) ? "Robot added.\n" : "Could not add robot.\n");
                }
                break;
            case 2:
                if (readRobotId(lab, id))
                {
                    const Robot* robot = lab.findRobot(id);
                    cout << *robot << " | Battery: " << robot->getBatteryLevel() << "%\n";
                }
                break;
            case 3:
                if (readName("Exact robot name (Enter to go back): ", name))
                {
                    showRobots(lab.findRobotsByName(name));
                }
                break;
            case 4:
                showRobots(lab.robotsByBattery());
                break;
            case 5:
                if (readRobotId(lab, id) && readName("New name (Enter to go back): ", name))
                {
                    cout << (lab.renameRobot(id, name) ? "Name updated.\n" : "Could not update the name.\n");
                }
                break;
            case 6:
                if (readRobotId(lab, id) && readBattery(battery))
                {
                    cout << (lab.updateBattery(id, battery) ? "Battery updated.\n"
                                                             : "Could not update the battery.\n");
                }
                break;
            case 7:
                if (readRobotId(lab, id))
                {
                    if (lab.deleteRobot(id))
                    {
                        cout << "Robot " << id << " and its sensor data deleted.\n";
                    }
                    else
                    {
                        cout << "Robot " << id << " still has mission records. "
                             << "Cancel any scheduled missions and delete its mission records first.\n";
                    }
                }
                break;
        }
    }
}

// Print the ID and type of each sensor in the list.
static void showSensors(const vector<const Sensor*>& sensors)
{
    size_t index = 0;
    while (index < sensors.size())
    {
        cout << "  " << sensors[index]->getId() << " | " << sensors[index]->getType() << '\n';
        ++index;
    }
}

// Handle menu choices for attaching, reading, listing, and removing sensors.
static void sensorMenu(RoboticsLab& lab)
{
    int choice;
    while (true)
    {
        showMenuTitle("SENSORS");
        cout << "  1. Attach sensor\n  2. List attached sensors\n"
             << "  3. Collect readings\n  4. Detach sensor\n\n  0. Back\n\n";
        if (!readChoice(4, choice) || choice == 0)
        {
            return;
        }

        string robotId;
        if (!readRobotId(lab, robotId))
        {
            continue;
        }

        if (choice == 1)
        {
            string sensorId;
            string type;
            if (readNewSensorId(lab, sensorId) && readType(type, "Distance", "Location", "Battery"))
            {
                string errorMessage;
                if (lab.attachSensor(robotId, sensorId, type, &errorMessage))
                {
                    cout << "Sensor " << sensorId << " attached to robot " << robotId << ".\n";
                }
                else
                {
                    cout << errorMessage << '\n';
                }
            }
            continue;
        }

        vector<const Sensor*> sensors = lab.getSensors(robotId);
        if (sensors.empty())
        {
            cout << "Robot " << robotId << " has no sensors attached.\n";
        }
        else if (choice == 2)
        {
            showSensors(sensors);
        }
        else if (choice == 3)
        {
            if (lab.collectReadings(robotId))
            {
                cout << "Readings added to the sensor log.\n";
            }
        }
        else
        {
            cout << "Sensors attached to " << robotId << ":\n";
            showSensors(sensors);
            string sensorId;
            while (readText("Sensor ID to detach (Enter to go back): ", sensorId) && !sensorId.empty())
            {
                if (lab.detachSensor(robotId, sensorId))
                {
                    cout << "Sensor " << sensorId << " detached from robot " << robotId << ".\n";
                    break;
                }
                cout << "Sensor " << sensorId << " is not attached to robot " << robotId
                     << ". Enter an ID from the list.\n";
            }
        }
    }
}

// Handle scheduling, running, canceling, and looking up missions.
static void missionMenu(RoboticsLab& lab)
{
    int choice;
    while (true)
    {
        showMenuTitle("MISSIONS");
        cout << "  1. Schedule mission\n  2. View mission queue\n"
             << "  3. Run next mission\n  4. Cancel mission\n  5. Find mission by ID\n"
             << "  6. Delete completed or canceled mission\n\n  0. Back\n\n";
        if (!readChoice(6, choice) || choice == 0)
        {
            return;
        }

        string id;
        string robotId;
        string type;
        int x;
        int y;

        switch (choice)
        {
            case 1:
                if (readNewMissionId(lab, id) && readRobotId(lab, robotId) &&
                    readType(type, "Survey", "Delivery") &&
                    readNumber("Target X (Enter to go back): ", x, true) &&
                    readNumber("Target Y (Enter to go back): ", y, true))
                {
                    cout << (lab.scheduleMission(id, robotId, type, x, y) ? "Mission scheduled.\n"
                                                                         : "Could not schedule the mission.\n");
                }
                break;
            case 2:
                cout << "Mission queue (first scheduled first):\n";
                showMissions(lab.getMissionQueue());
                break;
            case 3:
                cout << lab.runNextMission() << '\n';
                break;
            case 4:
            {
                cout << "Mission queue before cancellation:\n";
                vector<const Mission*> queued = lab.getMissionQueue();
                showMissions(queued);
                if (queued.empty())
                {
                    break;
                }

                while (readText("Mission ID to cancel (Enter to go back): ", id) && !id.empty())
                {
                    if (lab.cancelMission(id))
                    {
                        cout << id << " canceled.\nMission queue after cancellation:\n";
                        showMissions(lab.getMissionQueue());
                        break;
                    }

                    const Mission* mission = lab.findMission(id);
                    if (mission == nullptr)
                    {
                        cout << "Mission ID " << id << " was not found. Enter an ID from the queue.\n";
                    }
                    else
                    {
                        cout << "Mission " << id << " is " << mission->getStatusText()
                             << ". Only scheduled missions can be canceled.\n";
                    }
                }
                break;
            }
            case 5:
                while (readText("Mission ID (Enter to go back): ", id) && !id.empty())
                {
                    const Mission* mission = lab.findMission(id);
                    if (mission != nullptr)
                    {
                        showMission(*mission);
                        break;
                    }
                    cout << "Mission ID " << id << " was not found.\n";
                }
                break;
            case 6:
                while (readText("Mission ID to delete (Enter to go back): ", id) && !id.empty())
                {
                    const Mission* mission = lab.findMission(id);
                    if (mission == nullptr)
                    {
                        cout << "Mission ID " << id << " was not found.\n";
                    }
                    else if (mission->getStatus() == MissionStatus::Scheduled)
                    {
                        cout << "Mission " << id << " is still scheduled. Cancel it before deleting it.\n";
                    }
                    else if (lab.deleteMission(id))
                    {
                        cout << "Mission " << id << " deleted.\n";
                        break;
                    }
                }
                break;
        }
    }
}

// Let the user move a robot or undo or redo a move.
static void commandMenu(RoboticsLab& lab)
{
    int choice;
    while (true)
    {
        showMenuTitle("MANUAL COMMANDS");
        cout << "  1. Move robot\n  2. Undo last move\n"
             << "  3. Redo last move\n\n  0. Back\n\n";
        if (!readChoice(3, choice) || choice == 0)
        {
            return;
        }

        string id;
        if (!readRobotId(lab, id))
        {
            continue;
        }

        bool changed;
        if (choice == 1)
        {
            int x;
            int y;
            if (!readNumber("New X (Enter to go back): ", x, true) ||
                !readNumber("New Y (Enter to go back): ", y, true))
            {
                continue;
            }
            changed = lab.moveRobot(id, x, y);
        }
        else if (choice == 2)
        {
            changed = lab.undoMove(id);
        }
        else
        {
            changed = lab.replayMove(id);
        }

        if (changed)
        {
            cout << "Current position: " << *lab.findRobot(id) << '\n';
        }
        else if (choice == 1)
        {
            cout << "Could not move robot " << id << ".\n";
        }
        else
        {
            cout << "Robot " << id << (choice == 2 ? " has no move to undo.\n" : " has no move to redo.\n");
        }
    }
}

// Let the user choose which lab report to see.
static void reportMenu(const RoboticsLab& lab)
{
    int choice;
    while (true)
    {
        showMenuTitle("REPORTS");
        cout << "  1. Mission status report\n  2. Sensor log by robot ID\n"
             << "  3. Robot battery ranking\n\n  0. Back\n\n";
        if (!readChoice(3, choice) || choice == 0)
        {
            return;
        }

        if (choice == 1)
        {
            cout << "Mission status report:\n";
            showMissions(lab.getMissions());
        }
        else if (choice == 2)
        {
            string id;
            if (!readRobotId(lab, id))
            {
                continue;
            }
            vector<SensorReading> readings = lab.getReadings(id);
            if (readings.empty())
            {
                cout << "Robot " << id << " has no recorded sensor readings yet.\n";
            }

            size_t index = 0;
            while (index < readings.size())
            {
                cout << readings[index] << '\n';
                ++index;
            }
        }
        else
        {
            cout << "Battery ranking (highest first):\n";
            showRobots(lab.robotsByBattery());
        }
    }
}

// Print the old and new positions for the moves in a history.
static void showMoveHistory(const string& label, const vector<Command>& commands)
{
    cout << label << '\n';
    if (commands.empty())
    {
        cout << "  None.\n";
    }

    size_t index = 0;
    while (index < commands.size())
    {
        const Command& command = commands[index];
        cout << "  (" << command.getOldX() << ", " << command.getOldY()
             << ") -> (" << command.getNewX() << ", " << command.getNewY() << ")\n";
        ++index;
    }
}

// Show the current records and histories before the user saves.
static void showAllRecords(const RoboticsLab& lab)
{
    vector<Robot> robots = lab.robotsByBattery();
    cout << "\nRobots:\n";
    showRobots(robots);

    cout << "\nAttached sensors:\n";
    if (robots.empty())
    {
        cout << "No sensors attached.\n";
    }
    size_t robotIndex = 0;
    while (robotIndex < robots.size())
    {
        const string& id = robots[robotIndex].getId();
        vector<const Sensor*> sensors = lab.getSensors(id);
        cout << id << ":\n";
        if (sensors.empty())
        {
            cout << "  No sensors attached.\n";
        }

        showSensors(sensors);
        ++robotIndex;
    }

    cout << "\nMissions and statuses:\n";
    showMissions(lab.getMissions());
    cout << "\nPending mission queue (first scheduled first):\n";
    showMissions(lab.getMissionQueue());

    cout << "\nSensor readings (oldest first):\n";
    const vector<SensorReading>& readings = lab.getAllReadings();
    if (readings.empty())
    {
        cout << "No sensor readings.\n";
    }
    size_t readingIndex = 0;
    while (readingIndex < readings.size())
    {
        cout << readings[readingIndex] << '\n';
        ++readingIndex;
    }

    cout << "\nCommand history (next action first):\n";
    if (robots.empty())
    {
        cout << "No commands recorded.\n";
    }
    robotIndex = 0;
    while (robotIndex < robots.size())
    {
        const string& id = robots[robotIndex].getId();
        cout << id << ":\n";
        showMoveHistory("  Undo:", lab.getCommandHistory(id, false));
        showMoveHistory("  Redo:", lab.getCommandHistory(id, true));
        ++robotIndex;
    }
}

// Handle viewing, saving, reloading, backing up, and clearing lab records.
static void persistenceMenu(RoboticsLab& lab, Persistence& files)
{
    int choice;
    while (true)
    {
        showMenuTitle("SAVED RECORDS");
        cout << "  1. View current records\n  2. Save records\n  3. Reload saved records\n"
             << "  4. Export backup\n  5. Show file status\n"
             << "  6. Clear all lab records\n\n  0. Back\n\n";
        if (!readChoice(6, choice) || choice == 0)
        {
            return;
        }

        if (choice == 1)
        {
            cout << "\nCurrent lab records, including unsaved changes\n";
            showAllRecords(lab);
            continue;
        }
        if (choice == 2)
        {
            files.save(lab);
        }
        else if (choice == 3)
        {
            string answer;
            if (!readText("Reload lab_data.txt and replace current records? (y/n): ", answer))
            {
                return;
            }
            if (answer != "y")
            {
                cout << "Reload canceled.\n";
                continue;
            }
            files.load(lab);
        }
        else if (choice == 4)
        {
            files.backup(lab);
        }
        else if (choice == 5)
        {
            cout << "Save file: lab_data.txt\nBackup file: lab_backup.txt\n";
            if (!files.isSaveAllowed())
            {
                cout << "Automatic save is paused after a load error.\n";
            }
        }
        else
        {
            cout << "This clears all robots, sensors, missions, readings, and move history "
                 << "from the current lab. To keep a copy, go back and choose Export backup.\n";
            string answer;
            if (!readText("Type DELETE to confirm, or press Enter to cancel: ", answer))
            {
                return;
            }
            if (answer == "DELETE")
            {
                RoboticsLab emptyLab;
                lab.swapContents(emptyLab);
                cout << "All current lab records cleared. You can load sample records from the main menu.\n"
                     << "The main save file updates when you save or exit, if saving succeeds.\n";
            }
            else
            {
                cout << "Clear canceled. Your records are safe. "
                     << "To clear them, type DELETE in all capital letters.\n";
            }
            continue;
        }

        cout << files.getStatus() << '\n';
    }
}

// Let the user run the benchmark or return to the main menu.
static void performanceMenu()
{
    int choice;
    while (true)
    {
        showMenuTitle("PERFORMANCE");
        cout << "  1. Run benchmark\n\n  0. Back\n\n";
        if (!readChoice(1, choice) || choice == 0)
        {
            return;
        }
        runBenchmark(cout);
    }
}

// Show the main menu and open the section the user picks.
void runMenu(RoboticsLab& lab, Persistence& files)
{
    int choice;
    while (cin)
    {
        cout << "\n==========================================\n"
             << "               ROBOTICS LAB\n"
             << "      Mission & Sensor Data Manager\n"
             << "==========================================\n\n"
             << "Lab Operations\n"
             << "  1. Robots\n  2. Sensors\n  3. Missions\n  4. Manual Commands\n\n"
             << "Reports, Data, and Testing\n"
             << "  5. Reports\n  6. Load sample records\n  7. Saved Records\n"
             << "  8. Performance\n\n  0. Exit\n\n";
        if (!readChoice(8, choice) || choice == 0)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                robotMenu(lab);
                break;
            case 2:
                sensorMenu(lab);
                break;
            case 3:
                missionMenu(lab);
                break;
            case 4:
                commandMenu(lab);
                break;
            case 5:
                reportMenu(lab);
                break;
            case 6:
                cout << (lab.seedDemo() ? "Sample robots, sensors, and missions added.\n"
                         : "The sample can only be loaded into an empty lab.\n");
                break;
            case 7:
                persistenceMenu(lab, files);
                break;
            case 8:
                performanceMenu();
                break;
            default:
                cout << "Choose an option from this menu.\n";
        }
    }
}
