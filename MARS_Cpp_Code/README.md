# Robotics Lab Mission & Sensor Data Manager

Akashkumar Dilipbhai Patel | CSC-3422 / CSC-6021 Data Structures II

A C++ console simulation for managing lab robots, sensors, missions, and manual moves. All sample records are synthetic.

## Build and run

In a Linux or WSL terminal, open this folder and run:

    g++ -std=c++11 *.cpp -o robotics_lab.exe
    ./robotics_lab.exe

The app creates its files in the folder you run it from. For an empty lab, use **6. Load sample records** to add Scout, Carrier, and three missions. A separate sample file, **sample_lab_data.txt**, also contains three example sensor readings. To try file loading immediately, copy the sample to **lab_data.txt** in a fresh test folder before running the program.

## Main menu

| Option | Use |
| --- | --- |
| 1. Robots | Add, search by ID or exact name, list, rename, update battery, and delete. |
| 2. Sensors | Attach, list, or detach sensors, and collect readings. |
| 3. Missions | Schedule, list the queue, run, cancel, find by ID, and delete finished mission records. |
| 4. Manual Commands | Move, undo, and redo manually entered moves for a robot. |
| 5. Reports | Show mission status, sensor readings by robot ID, battery ranking, or a preview of all current records. |
| 6. Load sample records | Add the synthetic demonstration records to an empty lab. |
| 7. Saved Records | Save, reload, export a backup, check file status, view the last saved records, or clear the current lab. |
| 8. Performance | Time four operations and append the results to the performance log. |
| 0. Exit | Save and close. |

## Code and data structures

Menu.cpp handles prompts. RoboticsLab coordinates Robot, Sensor, Mission, and Command objects. The base Sensor and Mission classes provide virtual functions for their derived types. The templated MissionQueue and CommandStack both contain a templated LinkedList. The queue schedules missions in first-in, first-out order. The stack handles undo and replay in last-in, first-out order. Hash maps find robots and missions by ID.

A delivery costs ten battery percentage points in this simulation. Running a mission clears that robot's manual move history because the mission changes the robot's position outside the manual command stack.

Copying a RoboticsLab builds independent sensor and mission objects and preserves the order of the mission queue. The linked list also makes its own nodes when copied. Destruction releases the owned objects through smart pointers and the linked list's destructor.

## Class design updates

- Getters and setters cover the record fields. The lab returns read-only references to its stored sensors and missions. Update grouped records through the lab setters so robot IDs, queue order, and move histories can be validated together.
- Fifteen classes explicitly declare copy constructors. The linked list copies its nodes. The queue and stack inherit that behavior through their list members. A lab copy owns its own sensors and missions.
- Robot and SensorReading declare their output operators as friend functions. Mission, Persistence, and RoboticsLab also support stream output. Sensor, Mission, Command, LinkedList, MissionQueue, and CommandStack support equality. Mission equality compares IDs. Container equality compares items in order.
- DistanceSensor, LocationSensor, and BatterySensor override Sensor::read. SurveyMission and DeliveryMission override Mission::run and Mission::getType. The menu prints missions through the new stream operator, which calls the virtual getType function.
- File-saving flags and linked-list pointers have private setters because callers should update them through file operations or list operations.

## Text save format

Persistence.cpp reads **lab_data.txt** at launch and writes it when you choose Save or exit normally. Export Backup writes the same format to **lab_backup.txt**. The file starts with **ROBOTICS_LAB 1** and ends with **END**. Each record starts with its type on a separate line. Text fields occupy one line each and can include spaces. Numbers shown grouped in the table share one line.

**Reports → Preview all records** displays the current robots, attached sensors, mission statuses, pending queue, recorded readings, and undo/redo history. **Saved Records → Show saved records** displays the same information from **lab_data.txt** so you can review your last save while working on new changes.

**Saved Records → Clear all lab records** asks you to type `DELETE` before emptying the current lab. Use **Save records** or exit normally to write the changes to the main save file. An exported backup can still be restored. To start the demo again, choose **6. Load sample records** from the main menu after clearing the lab.

Detaching a sensor stops it from taking future readings. Earlier readings stay in the sensor log and can still be saved and reloaded.

| Record type | Fields in order |
| --- | --- |
| ROBOT | Robot ID, name, then X Y battery |
| SENSOR | Robot ID, sensor ID, type |
| MISSION | Mission ID, robot ID, type, status, then target X Y |
| READING | Robot ID, sensor ID, type, then first value second value |
| UNDO or REPLAY | Robot ID, then old X old Y new X new Y |

Scheduled missions appear in queue order. Command records are written from the bottom of each robot's stack to the top so the same order is rebuilt. Readings keep their recorded order. The second reading value stores the Y coordinate for location readings and is zero for distance and battery readings.

The program writes a temporary file beside the destination and replaces the destination after the write succeeds. Reload checks the full file before changing the open lab. If a file cannot be loaded, the program keeps the open records and pauses saving to the main file. Export Backup is still available. To restore a good backup, close the app, keep a copy of the damaged file, and copy the backup to **lab_data.txt** before restarting.

## Performance benchmark

Open **8. Performance**, then choose **1. Run benchmark**. Each run makes three temporary labs with 100, 1,000, and 5,000 synthetic robots and the same number of delivery missions. It measures four batches at each size. Every batch calls its operation once per record. The program prints the results and appends them to **performance_log.txt** with a UTC date and time.

| Timed operation | How to interpret it |
| --- | --- |
| Add robot | Hash-table insertion is average O(1) per robot. The batch also includes constructing and validating each record. |
| Find robot by ID | Hash-table lookup is average O(1) per search. A larger batch makes more searches. |
| Schedule mission | Hash lookup and insertion are average O(1) per call. Adding to the back of the linked-list queue is O(1). |
| Run next delivery | This test includes robot and mission lookup and O(1) queue removal. The sample robots have no attached sensors or command history. |

`std::chrono::steady_clock` measures elapsed time. **Total ms** is the duration of the whole batch in milliseconds. **Average time per action (microseconds)** is the average duration of one call in microseconds, calculated as total milliseconds × 1,000 ÷ calls. Compare the average per call across sizes and expect some variation. The numbers describe these runs on this machine. Big-O describes how the operations scale under the stated assumptions.
