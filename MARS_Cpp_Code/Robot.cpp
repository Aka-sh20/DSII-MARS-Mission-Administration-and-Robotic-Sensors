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

#include "Robot.h"

// Check whether the text is empty or only has whitespace.
static bool isBlank(const string& text)
{
    return text.find_first_not_of(" \t\n\r\f\v") == string::npos;
}

// Create an unassigned robot at the starting position with a full battery.
Robot::Robot()
{
    this->id = "UNASSIGNED";
    this->name = "Unnamed Robot";
    this->x = 0;
    this->y = 0;
    this->batteryLevel = 100;
}

// Start with the defaults, then use the given ID, name, and position if the text is valid.
Robot::Robot(const string& robotId, const string& robotName, const int startX, const int startY)
    : Robot()
{
    // Start with the default robot and fill it in only if both inputs are valid.
    if (isBlank(robotId) || isBlank(robotName))
    {
        return;
    }

    this->id = robotId;
    this->name = robotName;
    this->setPosition(startX, startY);
}

// Copy the other robot's ID, name, position, and battery level.
Robot::Robot(const Robot& other)
{
    this->id = other.id;
    this->name = other.name;
    this->x = other.x;
    this->y = other.y;
    this->batteryLevel = other.batteryLevel;
}

// Return the robot's ID.
const string& Robot::getId() const
{
    return this->id;
}

// Return the robot's name.
const string& Robot::getName() const
{
    return this->name;
}

// Return the robot's current X coordinate.
int Robot::getX() const
{
    return this->x;
}

// Return the robot's current Y coordinate.
int Robot::getY() const
{
    return this->y;
}

// Return the robot's current battery percentage.
int Robot::getBatteryLevel() const
{
    return this->batteryLevel;
}

// Change the robot's name if it is not blank.
bool Robot::setName(const string& newName)
{
    if (isBlank(newName))
    {
        return false;
    }

    this->name = newName;
    return true;
}

// Change both coordinates of the robot's position.
void Robot::setPosition(const int newX, const int newY)
{
    this->x = newX;
    this->y = newY;
}

// Change the battery percentage if it is between 0 and 100.
bool Robot::setBatteryLevel(const int newLevel)
{
    if (newLevel < 0 || newLevel > 100)
    {
        return false;
    }

    this->batteryLevel = newLevel;
    return true;
}

// Print the robot's ID, name, and position.
ostream& operator<<(ostream& output, const Robot& robot)
{
    output << robot.id << " - " << robot.name
           << " at (" << robot.getX() << ", " << robot.getY() << ")";
    return output;
}

// Change the ID if it is valid and is not the reserved default ID.
bool Robot::setId(const string& newId)
{
    if (isBlank(newId) || newId == "UNASSIGNED" || newId.find_first_of("\r\n") != string::npos)
    {
        return false;
    }

    this->id = newId;
    return true;
}

// Change the X coordinate and keep the current Y coordinate.
void Robot::setX(const int newX)
{
    this->setPosition(newX, this->y);
}

// Change the Y coordinate and keep the current X coordinate.
void Robot::setY(const int newY)
{
    this->setPosition(this->x, newY);
}
