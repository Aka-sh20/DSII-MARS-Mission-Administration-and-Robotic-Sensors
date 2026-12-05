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

#include "Benchmark.h"
#include "RoboticsLab.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
using namespace chrono;

const int averageColumnWidth = 42;

// Return the time since the timer started, in milliseconds.
static double elapsedMilliseconds(const steady_clock::time_point start)
{
    return duration<double, milli>(steady_clock::now() - start).count();
}

// Print one benchmark result with the total time and the average per operation.
static void showTime(ostream& report, const int count, const string& operation,
                     const double milliseconds, const string& explanation)
{
    report << left << setw(10) << count
           << setw(24) << operation
           << right << setw(12) << milliseconds
           << setw(averageColumnWidth) << milliseconds * 1000 / count
           << "  " << explanation << '\n';
}

// Time robot and mission operations using a fresh set of test records.
static void timeDataset(const int count, ostream& report)
{
    // Use a fresh lab for each dataset so the user's records are never touched.
    RoboticsLab testLab;
    vector<string> robotIds;
    vector<string> missionIds;
    int index = 0;
    while (index < count)
    {
        robotIds.push_back("BR" + to_string(index + 1));
        missionIds.push_back("BM" + to_string(index + 1));
        ++index;
    }

    int added = 0;
    index = 0;
    auto start = steady_clock::now();
    while (index < count)
    {
        if (testLab.addRobot(robotIds[index], "Benchmark Robot", 0, 0))
        {
            ++added;
        }
        ++index;
    }
    double insertTime = elapsedMilliseconds(start);

    int found = 0;
    index = 0;
    start = steady_clock::now();
    while (index < count)
    {
        if (testLab.findRobot(robotIds[index]) != nullptr)
        {
            ++found;
        }
        ++index;
    }
    double searchTime = elapsedMilliseconds(start);

    int scheduled = 0;
    index = 0;
    start = steady_clock::now();
    while (index < count)
    {
        if (testLab.scheduleMission(missionIds[index], robotIds[index], "Delivery", 3, 4))
        {
            ++scheduled;
        }
        ++index;
    }
    double scheduleTime = elapsedMilliseconds(start);

    index = 0;
    start = steady_clock::now();
    while (index < count)
    {
        testLab.runNextMission();
        ++index;
    }
    double dispatchTime = elapsedMilliseconds(start);

    if (added != count || found != count || scheduled != count || !testLab.getMissionQueue().empty())
    {
        throw runtime_error("The benchmark did not finish all sample operations.");
    }

    showTime(report, count, "Add robot", insertTime, "Hash insert: average O(1) per call.");
    showTime(report, count, "Find robot by ID", searchTime, "Hash lookup: average O(1) per call.");
    showTime(report, count, "Schedule mission", scheduleTime, "Hash insert/lookup plus O(1) queue append.");
    showTime(report, count, "Run next delivery", dispatchTime, "Hash lookup plus O(1) removal from the queue front.");
}

// Run the benchmark, display the results, and append them to the log.
bool runBenchmark(ostream& output)
{
    try
    {
        time_t now = time(nullptr);
        const tm* utc = gmtime(&now);
        if (utc == nullptr)
        {
            throw runtime_error("Could not read the current date and time.");
        }

        ostringstream report;
        report << "Performance benchmark | " << put_time(utc, "%Y-%m-%d %H:%M:%S") << " UTC\n"
               << "Each row times one call per sample record. The lab uses synthetic robots and deliveries.\n"
               << left << setw(10) << "Records" << setw(24) << "Operation"
               << right << setw(12) << "Total ms" << setw(averageColumnWidth) << "Average time per action (microseconds)"
               << "  Interpretation\n" << fixed << setprecision(3);

        const int sizes[] = {100, 1000, 5000};
        int index = 0;
        while (index < 3)
        {
            timeDataset(sizes[index], report);
            ++index;
        }

        report << "Total ms is the time for the whole batch in milliseconds.\n"
               << "These sample deliveries use no sensors or manual move history. Times vary by machine and run.\n";

        string reportText = report.str();
        output << '\n' << reportText;

        ofstream log("performance_log.txt", ios::app);
        if (!log)
        {
            output << "Could not open performance_log.txt for writing.\n";
            return false;
        }
        log << reportText << '\n';
        log.close();
        if (!log)
        {
            output << "Could not finish writing performance_log.txt.\n";
            return false;
        }

        output << "Results appended to performance_log.txt.\n";
        return true;
    }
    catch (const exception& error)
    {
        output << "Benchmark failed. " << error.what() << '\n';
        return false;
    }
}
