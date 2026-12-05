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

#include "Command.h"

// Save the robot's current position and the position it should move to.
Command::Command(const Robot& robot, const int newX, const int newY)
    : Command(robot.getId(), robot.getX(), robot.getY(), newX, newY)
{
}

// Build a move record from a robot ID and two saved positions.
Command::Command(const string& id, const int oldX, const int oldY, const int newX, const int newY)
    : robotId(id), oldX(oldX), oldY(oldY), newX(newX), newY(newY)
{
}

// Return the ID of the robot this move belongs to.
const string& Command::getRobotId() const
{
    return this->robotId;
}

// Return the X position before the move.
int Command::getOldX() const
{
    return this->oldX;
}

// Return the Y position before the move.
int Command::getOldY() const
{
    return this->oldY;
}

// Return the X position after the move.
int Command::getNewX() const
{
    return this->newX;
}

// Return the Y position after the move.
int Command::getNewY() const
{
    return this->newY;
}

// Move the right robot forward if it is still at the starting position.
bool Command::apply(Robot& robot) const
{
    if (robot.getId() != this->robotId || robot.getX() != this->oldX || robot.getY() != this->oldY)
    {
        return false;
    }

    robot.setPosition(this->newX, this->newY);
    return true;
}

// Move the right robot back if it is still at the ending position.
bool Command::undo(Robot& robot) const
{
    if (robot.getId() != this->robotId || robot.getX() != this->newX || robot.getY() != this->newY)
    {
        return false;
    }

    robot.setPosition(this->oldX, this->oldY);
    return true;
}

// Change the robot ID after checking that it is valid.
bool Command::setRobotId(const string& newRobotId)
{
    if (newRobotId == "UNASSIGNED" ||
        newRobotId.find_first_not_of(" \t\r\n\f\v") == string::npos ||
        newRobotId.find_first_of("\r\n") != string::npos)
    {
        return false;
    }

    this->robotId = newRobotId;
    return true;
}

// Change the starting X position in the move record.
void Command::setOldX(const int value)
{
    this->oldX = value;
}

// Change the starting Y position in the move record.
void Command::setOldY(const int value)
{
    this->oldY = value;
}

// Change the ending X position in the move record.
void Command::setNewX(const int value)
{
    this->newX = value;
}

// Change the ending Y position in the move record.
void Command::setNewY(const int value)
{
    this->newY = value;
}

// Check whether both commands use the same robot and positions.
bool Command::operator==(const Command& other) const
{
    return this->robotId == other.robotId && this->oldX == other.oldX && this->oldY == other.oldY &&
           this->newX == other.newX && this->newY == other.newY;
}
