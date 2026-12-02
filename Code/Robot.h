#ifndef ROBOT_H
#define ROBOT_H

#include <iostream>
#include <string>

using namespace std;

class Robot
{
public:
    Robot();
    Robot(const string& robotId, const string& robotName, int startX, int startY);
    Robot(const Robot& other);

    const string& getId() const;
    const string& getName() const;
    int getX() const;
    int getY() const;
    int getBatteryLevel() const;

    bool setName(const string& newName);
    bool setBatteryLevel(int newLevel);
    void setPosition(int newX, int newY);

private:
    string id;
    string name;
    int x;
    int y;
    int batteryLevel;
};

ostream& operator<<(ostream& output, const Robot& robot);

#endif
