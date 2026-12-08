# Design and Implementation of MARS: A C++ Mission Administration and Robotic Sensor System Using Advanced OOP and Data Structures

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue) ![Platform](https://img.shields.io/badge/Platform-Ubuntu-orange)

**Concordia University Chicago | Faculty advisor: Dr. Victor Govindaswamy**

Akashkumar Dilipbhai Patel | CSC-3422 / CSC-6021 Data Structures II

A C++ robotics management system featuring advanced object-oriented programming, custom data structures, mission scheduling, sensor management, UML design, data persistence, and performance benchmarking.

## Build and run

In a Linux or WSL terminal, open this folder and run:

    g++ *.cpp -o robotics_lab.exe
    ./robotics_lab.exe

The app creates its files in the folder you run it from. For an empty lab, use **6. Load sample records** to add Scout, Carrier, and three missions. A separate sample file, **sample_lab_data.txt**, also contains three example sensor readings. To try file loading immediately, copy the sample to **lab_data.txt** in a fresh test folder before running the program.

## Main menu

| Option | Use |
| --- | --- |
| 1. Robots | Add, search by ID or exact name, list, rename, update battery, and delete. |
| 2. Sensors | Attach, list, or detach sensors, and collect readings. |
| 3. Missions | Schedule, list the queue, run, cancel, find by ID, and delete finished mission records. |
| 4. Manual Commands | Move, undo, and redo manually entered moves for a robot. |
| 5. Reports | Show mission status, sensor readings by robot ID, battery ranking. |
| 6. Load sample records | Add the synthetic demonstration records to an empty lab. |
| 7. Saved Records | View current records, save, reload, export a backup, check file status, or clear the current lab. |
| 8. Performance | Time four operations and append the results to the performance log. |
| 0. Exit | Save and close. |

## Code and data structures

Menu.cpp handles prompts. RoboticsLab coordinates Robot, Sensor, Mission, and Command objects. The base Sensor and Mission classes provide virtual functions for their derived types. The templated MissionQueue and CommandStack both contain a templated LinkedList. The queue schedules missions in first-in, first-out order. The stack handles undo and redo in last-in, first-out order. Hash maps find robots and missions by ID.

A delivery costs ten battery percentage points in this simulation. Running a mission clears that robot's manual move history because the mission changes the robot's position outside the manual command stack.

Copying a RoboticsLab builds independent sensor and mission objects and preserves the order of the mission queue. The linked list also makes its own nodes when copied. Destruction releases the owned objects through smart pointers and the linked list's destructor.

## Text save format

Persistence.cpp reads **lab_data.txt** at launch and writes it when you choose Save or exit normally. Export Backup writes the same format to **lab_backup.txt**. The file starts with **ROBOTICS_LAB 1** and ends with **END**. Each record starts with its type on a separate line. Text fields occupy one line each and can include spaces. Numbers shown grouped in the table share one line.

**Saved Records → View current records** displays the active robots, sensors, missions, pending queue, readings and undo/redo history, including unsaved changes.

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


## Submenu map

All submenus use 0 to return.

| Menu | Options in order |
|---|---|
| Robots | Add robot; find by ID; find by name; list; rename; update battery; delete |
| Sensors | Attach; list attached; collect readings; detach |
| Missions | Schedule; view queue; run next; cancel; find by ID; delete completed or canceled |
| Manual Commands | Move; undo; redo |
| Reports | Mission status; sensor log by robot ID; battery ranking |
| Saved Records | View current records; save; reload; export backup; file status; clear all |
| Performance | Run benchmark |

## Architecture and OOP

| Class or module | Responsibility |
|---|---|
| Robot | Private ID, name, coordinates and battery; validated setters and const getters |
| Sensor and derived classes | Polymorphic distance, location and battery readings |
| SensorReading | Stores a historical measurement snapshot |
| Mission, SurveyMission, DeliveryMission | Shared mission interface with specialized execution |
| Command | Stores old and new positions for manual movement |
| RoboticsLab | Coordinates domain objects, hash maps, queues and histories |
| LinkedList<T>, MissionQueue<T>, CommandStack<T> | Custom templates; queue and stack compose a linked list |
| Persistence | Validated loading, saving and backup |
| Menu / Benchmark / main | Interface, timing, startup and shutdown |

Encapsulation, const correctness, virtual functions, composition and deep copying are used throughout the design. Robot supports default, parameterized and copy construction. The linked list and lab implement copy assignment and cleanup for owned records. Output operators format Robot and SensorReading; Mission equality compares IDs. Template definitions live in `.tpp` files included by their matching headers.

### System architecture
[Organizational UML (PDF)](UML/MARS_Organizational_UML.pdf)

[System Architecture UML (PDF)](UML/MARS_System_Architecture_UML.pdf)

[Class UML (PDF)](UML/MARS_Class_UML.pdf)

## Example workflow

Load sample records from main menu option 6. Scout (R101) starts at (3, 4) with 85% battery. A distance reading is 5 units from base. Survey M101 moves Scout to (6, 8), where the distance is 10 units. Canceling M103 from the initial queue M101 → M103 → M102 preserves M101 → M102. Running M101 leaves M102 pending. The report retains the canceled mission status. A manual move to (10, 12) can be undone and redone.

![Main menu](screenshots/main_menu.png)

[More menu screenshots](screenshots/)

## Complexity and benchmark evidence

| Operation | Expected complexity |
|---|---|
| ID lookup | Average O(1), worst O(n) |
| Name search | O(n) |
| Queue append / front removal | O(1) |
| Cancel a specific queued mission | O(n) |
| Stack push / pop | O(1) |
| Filter sensor log | O(r), where r is the number of readings |
| Battery ranking | O(n log n) sorting |

Recorded results from November 24, 2026: each cell is total milliseconds / average microseconds per call.

| Operation | 100 | 1,000 | 5,000 |
|---|---:|---:|---:|
| Add robot | 0.071 / 0.710 | 0.840 / 0.840 | 4.008 / 0.802 |
| Find by ID | 0.010 / 0.100 | 0.095 / 0.095 | 0.492 / 0.098 |
| Schedule mission | 0.125 / 1.253 | 0.986 / 0.986 | 7.651 / 1.530 |
| Run delivery | 0.036 / 0.365 | 1.065 / 1.065 | 2.270 / 0.454 |

## Assumptions and limitations

MARS is a console simulation, not physical robot control. Coordinates are simulated, distance is measured from (0, 0), and delivery consumes ten battery percentage points. Survey requires an attached sensor; delivery requires sufficient battery. The queue is FIFO, not an optimized route scheduler. All example data are synthetic. Benchmark results are machine-dependent and do not cover sensor-heavy survey workloads.

## Future work

- AI/ML: unusual sensor reading detection and battery usage prediction.
- Quantum-inspired optimization: compare mission allocation with FIFO scheduling.
- Blockchain: investigate tamper-evident mission event history.
- Autonomous robotics: obstacle-aware navigation and future LiDAR integration.

These are proposed research directions, not implemented features.

## Project materials and portfolio links

- [Technical presentation (PowerPoint)](Presentation/MARS_Presentation.pdf)
- [Research poster (PowerPoint)](Presentation/MARS_Research_Poster.pdf)
- [Technical presentation narration](scripts/Technical_Presentation_Script.docx)
- [Demo and poster narration](scripts/Demo_and_Poster_Script.docx)
- YouTube video 1 — Technical presentation and UML: **[https://youtu.be/TP72VPrew_k]**
- YouTube video 2 — Live demonstration and poster: **[https://youtu.be/iB5_CsZltZU]**
- Youtube Video 3 - MARS Organizational UML Explained : **[https://youtu.be/-OHE2B1ZOec]**
- Youtube Video 4 - MARS Class UML Explained : **[https://youtu.be/Q0RTtRMXOZQ]**
- LinkedIn post 1 — Technical presentation: **[https://www.linkedin.com/posts/patel-akash-51a395208_cpp-datastructures-algorithms-share-7533741345337831424-amUX/?utm_source=share&utm_medium=member_desktop&rcm=ACoAADS84aYB4gqMkxKBoN4DtiRjbRRovxbcl-w]**
- LinkedIn post 2 — Demonstration and poster: **[https://www.linkedin.com/posts/patel-akash-51a395208_cpp-robotics-datastructures-share-7533742385223368704-jzBj/?utm_source=share&utm_medium=member_desktop&rcm=ACoAADS84aYB4gqMkxKBoN4DtiRjbRRovxbcl-w]**
- LinkedIn post 3 — MARS Organizational UML Explained: **[https://www.linkedin.com/posts/patel-akash-51a395208_cpp-organizationaluml-uml-share-7534838229343158272-N_-k/?utm_source=share&utm_medium=member_desktop&rcm=ACoAADS84aYB4gqMkxKBoN4DtiRjbRRovxbcl-w]**
- LinkedIn post 4 - MARS Class UML Explained : **[https://www.linkedin.com/posts/patel-akash-51a395208_cpp-classuml-oop-share-7534839316997488640-ZmwQ/?utm_source=share&utm_medium=member_desktop&rcm=ACoAADS84aYB4gqMkxKBoN4DtiRjbRRovxbcl-w]**

## Acknowledgment

I sincerely thank Dr. Victor Govindaswamy for his guidance, encouragement and feedback throughout Data Structures II. His emphasis on understanding the logic behind programming concepts helped me connect classroom learning to a working application. I appreciate the opportunity to design, test and explain this project and to develop my confidence in problem-solving and software engineering.
