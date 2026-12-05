# Robotics Lab test results

The Robotics Lab program was compiled and tested on Linux using C++11.Each test group used a separate working folder and synthetic records.

    g++ *.cpp -o robotics_lab.exe

| Check | Input or action | Observed result |
| --- | --- | --- |
| Invalid menu and empty queue | Enter abc as a menu choice, then run a mission in an empty lab. | The menu asked for a whole number. The empty queue reported that it had no missions. |
| Duplicate and invalid updates | Add R1 twice, rename it using only spaces, and try to set its battery to 101. | Only one robot was added. It kept its original name and 100% battery. |
| Cancel a middle mission | Load the sample records, then cancel M103 through the Missions menu. | Before cancellation the queue showed M101, M103, M102. After cancellation it showed M101, M102. |
| Survey and reports | Run M101, then open the mission status report, sensor log, and battery ranking. | M101 showed Completed, M103 showed Canceled, and M102 showed Scheduled. The log included location (6, 8) for R101. The ranking listed higher battery levels first. |
| Undo, replay, and restart | Move Scout to (10, 12), undo, replay, exit, restart, and undo again. | The move and replay reached (10, 12). Undo before and after restart restored (6, 8). |
| Backup and startup load | Export a backup, exit, restart, and view the pending queue and sensor log. | The backup matched the saved records. Startup loaded the data, the queue contained M102, and the survey log remained visible. |
| Damaged save file | Start with an incomplete record, create sample records, and attempt a reload. | The app reported the load error, kept Scout in memory, and left the damaged file untouched at exit. |
| Benchmark and log | Run the benchmark twice using the sample save file. | Each run recorded four operations across three dataset sizes. The second report was appended and the lab save file remained byte-for-byte unchanged. |
| Log write failure | Run the benchmark when a directory already occupies the log filename. | The timing report still appeared, the app reported it could not write the log, and the menu remained usable. |
| Lab copy and assignment | Copy a lab that has saved readings, a pending queue, canceled and completed missions, and undo/replay history. Modify the copied lab, then test assignment and self-assignment. | Copied sensors and missions had different addresses. The queue order and readings were preserved. Renaming, replaying, undoing, and canceling in the copy left the original lab unchanged. |

## Final update checks

The final build was recompiled with the C++11 command above and tested with separate temporary save folders.

| Check | Observed result |
| --- | --- |
| Input checks and retry | Invalid menu choices, reserved or duplicate robot IDs, duplicate sensor and mission IDs, missing robots, invalid types, and an out-of-range battery value had specific messages. Users could correct the affected field or go back. |
| Detach sensor and restart | The sensor disappeared from the attached list. Its earlier readings stayed in the log after saving and restarting. |
| Current and saved previews | The current preview included a newly added robot. The saved preview showed the last save and left the current lab intact. |
| Clear records and backup | Pressing Enter canceled the clear. Typing DELETE emptied the lab, and sample records could be loaded again. Saving an empty lab and restarting worked, and the exported backup stayed intact. |
| Existing and damaged save files | The existing sample save loaded and ran a mission. A damaged save produced an error and its contents were preserved. |
| Mission order and redo | The next mission still ran in scheduling order. Undo and redo restored the expected positions. |
| Benchmark | The updated average-time column appeared in both the terminal and the saved log. |

The included performance_log.txt contains measured output from the final build.
