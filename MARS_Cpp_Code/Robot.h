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

#ifndef ROBOT_H
#define ROBOT_H

#include <iostream>
#include <string>

using namespace std;

class Robot
{
public:
    // Create an unassigned robot at the starting position with a full battery.
    Robot();
    // Start with the defaults, then use the given ID, name, and position if the text is
    // valid.
    Robot(const string& robotId, const string& robotName, const int startX, const int startY);
    // Copy the other robot's ID, name, position, and battery level.
    Robot(const Robot& other);

    // Return the robot's ID.
    const string& getId() const;
    // Return the robot's name.
    const string& getName() const;
    // Return the robot's current X coordinate.
    int getX() const;
    // Return the robot's current Y coordinate.
    int getY() const;
    // Return the robot's current battery percentage.
    int getBatteryLevel() const;

    // Change the robot's name if it is not blank.
    bool setName(const string& newName);
    // Change the battery percentage if it is between 0 and 100.
    bool setBatteryLevel(const int newLevel);
    // Change both coordinates of the robot's position.
    void setPosition(const int newX, const int newY);

    // Change the ID if it is valid and is not the reserved default ID.
    bool setId(const string& newId);
    // Change the X coordinate and keep the current Y coordinate.
    void setX(const int newX);
    // Change the Y coordinate and keep the current X coordinate.
    void setY(const int newY);

    // Print the robot's ID, name, and position.
    friend ostream& operator<<(ostream& output, const Robot& robot);

private:
    string id;
    string name;
    int x;
    int y;
    int batteryLevel;
};

// Print the robot's ID, name, and position.
ostream& operator<<(ostream& output, const Robot& robot);

#endif
