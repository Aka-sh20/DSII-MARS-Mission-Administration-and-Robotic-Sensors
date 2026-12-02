#include "Command.h"

Command::Command(const Robot& robot, int newX, int newY)
    : Command(robot.getId(), robot.getX(), robot.getY(), newX, newY)
{
}

Command::Command(const string& id, int oldX, int oldY, int newX, int newY)
    : robotId(id), oldX(oldX), oldY(oldY), newX(newX), newY(newY)
{
}

const string& Command::getRobotId() const
{
    return robotId;
}

int Command::getOldX() const
{
    return oldX;
}

int Command::getOldY() const
{
    return oldY;
}

int Command::getNewX() const
{
    return newX;
}

int Command::getNewY() const
{
    return newY;
}

bool Command::apply(Robot& robot) const
{
    if (robot.getId() != robotId || robot.getX() != oldX || robot.getY() != oldY)
    {
        return false;
    }

    robot.setPosition(newX, newY);
    return true;
}

bool Command::undo(Robot& robot) const
{
    if (robot.getId() != robotId || robot.getX() != newX || robot.getY() != newY)
    {
        return false;
    }

    robot.setPosition(oldX, oldY);
    return true;
}
