# Real-Time Operating Systems: EDF vs. RM vs. DM in FreeRTOS

**ECE 5550 Real-Time Operating Systems · Ethan Kao**

## Final project: Earliest-Deadline-First scheduling in FreeRTOS

*With Jeffy Ngo*

FreeRTOS ships with fixed-priority scheduling. We added **Earliest-Deadline-First (EDF)** dynamic scheduling and benchmarked it against two fixed-priority policies on the same periodic task sets:

- **Rate Monotonic (RM)**
- **Deadline Monotonic (DM)**

- **Implementation:**
  - One scheduler module (`scheduler.cpp` / `scheduler.h`) runs all three policies, so they can be switched during testing.
  - A new `prvSetEDFPriorities()` raises the ready task with the earliest *absolute* deadline to the highest priority.
  - It only calls `vTaskPrioritySet()` when the order actually changes, to keep overhead low.
- **Hypothesis tested:** EDF should miss fewer deadlines as processor utilization rises and relative deadlines vary. RM and DM are simpler but less flexible.

📄 Report, demo video and scheduler source (`final project.zip`): [`Final Project/`](Final%20Project)

## Projects and homework

| Folder | Topic |
|---|---|
| `Project 1` | FreeRTOS tasks on Arduino (`question2.ino`, `question3.ino`) and a modified FreeRTOS `tasks.c` |
| `Project 2` | Write-up and starter code |
| `Project 3`, `Project 4` | Scheduling projects |
| `HW 1`–`HW 4` | Real-time scheduling theory |

**Tech:** C · C++ · FreeRTOS · Arduino
