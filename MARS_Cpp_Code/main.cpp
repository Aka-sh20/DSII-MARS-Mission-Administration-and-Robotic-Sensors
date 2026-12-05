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

#include "Menu.h"

// Load the saved lab, run the menu, and save the lab before exiting.
int main()
{
    RoboticsLab lab;
    Persistence files;

    files.load(lab);
    cout << files.getStatus() << '\n';

    runMenu(lab, files);

    const bool saved = files.save(lab);
    cout << files.getStatus() << "\nGoodbye.\n";
    if (!saved)
    {
        return 1;
    }
    return 0;
}
