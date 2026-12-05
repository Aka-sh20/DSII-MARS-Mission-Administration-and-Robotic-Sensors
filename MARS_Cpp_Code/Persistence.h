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

#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "RoboticsLab.h"

class Persistence
{
public:
    // Set the starting file status and allow saving.
    Persistence();
    // Copy the file status and save permission from another object of the same type.
    Persistence(const Persistence& other) = default;

    // Read and check the save file before replacing the current lab.
    bool load(RoboticsLab& lab);
    // Save the current lab when saving is allowed and record the result.
    bool save(const RoboticsLab& lab);
    // Write a separate backup file and record the result.
    bool backup(const RoboticsLab& lab);
    // Return the message from the last file action.
    const string& getStatus() const;
    // Check whether the main save file can be written.
    bool isSaveAllowed() const;

private:
    string status;
    bool canSave;

    // Store a new message about a file action.
    void setStatus(const string& newStatus);
    // Turn saving to the main file on or off.
    void setSaveAllowed(const bool allowed);
};

// Print the current file status message.
ostream& operator<<(ostream& output, const Persistence& files);

#endif
