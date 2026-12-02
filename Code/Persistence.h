#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "RoboticsLab.h"

class Persistence
{
public:
    Persistence();

    bool load(RoboticsLab& lab);
    bool save(const RoboticsLab& lab);
    bool backup(const RoboticsLab& lab);
    const string& getStatus() const;
    bool isSaveAllowed() const;

private:
    string status;
    bool canSave;
};

#endif
