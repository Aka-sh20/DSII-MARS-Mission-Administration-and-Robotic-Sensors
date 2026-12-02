#include "Robot.h"

// Return true for empty text or text with only whitespace.
static bool isBlank(const string& text)
{
    string::size_type index = 0;

    while (index < text.length())
    {
        char letter = text[index];

        if (letter != ' ' && letter != '\t' && letter != '\n' &&
            letter != '\r' && letter != '\f' && letter != '\v')
        {
            return false;
        }

        index++;
    }

    return true;
}

Robot::Robot()
{
    id = "UNASSIGNED";
    name = "Unnamed Robot";
    x = 0;
    y = 0;
    batteryLevel = 100;
}

Robot::Robot(const string& robotId, const string& robotName, int startX, int startY)
    : Robot()
{
    // Start with the default robot and fill it in only if both inputs are valid.
    if (isBlank(robotId) || isBlank(robotName))
    {
        return;
    }

    id = robotId;
    name = robotName;
    setPosition(startX, startY);
}

Robot::Robot(const Robot& other)
{
    id = other.id;
    name = other.name;
    x = other.x;
    y = other.y;
    batteryLevel = other.batteryLevel;
}

const string& Robot::getId() const
{
    return id;
}

const string& Robot::getName() const
{
    return name;
}

int Robot::getX() const
{
    return x;
}

int Robot::getY() const
{
    return y;
}

int Robot::getBatteryLevel() const
{
    return batteryLevel;
}

bool Robot::setName(const string& newName)
{
    if (isBlank(newName))
    {
        return false;
    }

    name = newName;
    return true;
}

void Robot::setPosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

bool Robot::setBatteryLevel(int newLevel)
{
    if (newLevel < 0 || newLevel > 100)
    {
        return false;
    }

    batteryLevel = newLevel;
    return true;
}

ostream& operator<<(ostream& output, const Robot& robot)
{
    output << robot.getId() << " - " << robot.getName()
           << " at (" << robot.getX() << ", " << robot.getY() << ")";
    return output;
}
