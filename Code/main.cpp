#include "Menu.h"

int main()
{
    RoboticsLab lab;
    Persistence files;

    files.load(lab);
    cout << files.getStatus() << '\n';

    runMenu(lab, files);

    bool saved = files.save(lab);
    cout << files.getStatus() << "\nGoodbye.\n";
    if (!saved)
    {
        return 1;
    }
    return 0;
}
