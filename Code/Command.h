#ifndef COMMAND_H
#define COMMAND_H

#include "Robot.h"

class Command
{
public:
    Command(const Robot& robot, int newX, int newY);
    Command(const string& id, int oldX, int oldY, int newX, int newY);

    const string& getRobotId() const;
    int getOldX() const;
    int getOldY() const;
    int getNewX() const;
    int getNewY() const;

    bool apply(Robot& robot) const;
    bool undo(Robot& robot) const;

private:
    string robotId;
    int oldX;
    int oldY;
    int newX;
    int newY;
};

#endif
