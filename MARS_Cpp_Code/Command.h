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

#ifndef COMMAND_H
#define COMMAND_H

#include "Robot.h"

class Command
{
public:
    // Save the robot's current position and the position it should move to.
    Command(const Robot& robot, const int newX, const int newY);
    // Build a move record from a robot ID and two saved positions.
    Command(const string& id, const int oldX, const int oldY, const int newX, const int newY);
    // Copy the move record from another object of the same type.
    Command(const Command& other) = default;

    // Return the ID of the robot this move belongs to.
    const string& getRobotId() const;
    // Return the X position before the move.
    int getOldX() const;
    // Return the Y position before the move.
    int getOldY() const;
    // Return the X position after the move.
    int getNewX() const;
    // Return the Y position after the move.
    int getNewY() const;

    // Move the right robot forward if it is still at the starting position.
    bool apply(Robot& robot) const;
    // Move the right robot back if it is still at the ending position.
    bool undo(Robot& robot) const;

    // Change the robot ID after checking that it is valid.
    bool setRobotId(const string& newRobotId);
    // Change the starting X position in the move record.
    void setOldX(const int value);
    // Change the starting Y position in the move record.
    void setOldY(const int value);
    // Change the ending X position in the move record.
    void setNewX(const int value);
    // Change the ending Y position in the move record.
    void setNewY(const int value);
    // Check whether both commands use the same robot and positions.
    bool operator==(const Command& other) const;

private:
    string robotId;
    int oldX;
    int oldY;
    int newX;
    int newY;
};

#endif
