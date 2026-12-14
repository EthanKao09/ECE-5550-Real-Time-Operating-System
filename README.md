# Real-Time Operating Systems (ECE 5550)

## Final project: EDF scheduling in FreeRTOS

With Jeffy Ngo.

FreeRTOS only does fixed-priority scheduling out of the box. We added earliest-deadline-first (EDF) and compared it against rate monotonic (RM) and deadline monotonic (DM) on the same periodic task sets.

- All three policies live in one scheduler module (`scheduler.cpp` / `scheduler.h`), so we could switch between them for testing.
- For EDF, `prvSetEDFPriorities()` gives the highest priority to the ready task with the earliest absolute deadline.
- It only calls `vTaskPrioritySet()` when the order actually changes, to keep overhead down.
- What we expected: EDF misses fewer deadlines as CPU utilization goes up.

The report, a demo video and the scheduler code (`final project.zip`) are in `Final Project/`.

## Other work

- Project 1: FreeRTOS tasks on an Arduino (`question2.ino`, `question3.ino`) and a modified `tasks.c`
- Projects 2 to 4: scheduling projects and write-ups
- HW 1 to 4: homework
