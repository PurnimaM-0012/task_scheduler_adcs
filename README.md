# task_scheduler_adcs
# Time-Triggered Cooperative Scheduler (ADCS board)

A time-triggered cooperative scheduler for the STM32U5. Tasks run one after
another in a fixed order, and none can interrupt another.

## How it works

- On every tick, the scheduler checks a task table and runs the tasks that are due.
- The tick length is normally the **greatest common divisor (GCD)** of the periods of all tasks.
- Here the tick is **1 ms**: gyros run every 10 ms and magnetometers every 27 ms, and the GCD of 10 and 27 is 1.
- A scheduler can be viewed as a **timer interrupt service routine shared by all the tasks**.

## Components of a task scheduler

| Component | In this project |
|---|---|
| Scheduler data structure: holds the relevant information about each task | `task_entry_t` rows in `k_task_table` |
| Initialisation function: sets up the timer interrupt that decides when tasks run | `HAL_Init()` starts SysTick, so no separate function is needed |
| Interrupt service routine | `SysTick_Handler`, which calls `HAL_IncTick` |
| Function that adds tasks to the scheduler | Not needed: the table is fixed at build time |
| Dispatcher: leads to the execution of tasks | `run_tick()` and `run_task()`, called from the main loop |

## Tick source

- **Tick:** one period of a timer.
- The SysTick interrupt fires every **1 ms**. `HAL_IncTick` counts these interrupts, and the main loop reads the count.
- When a new tick is pending, the main loop calls the dispatcher. When nothing is pending, it calls `__WFI()`.
- `__WFI()` (wait for interrupt) stops the processor until an interrupt arrives, to save power.
- 1 ms divides every task period exactly. The fastest tasks are the gyros at 100 Hz (a new sample every 10 ms).
- `HAL_IncTick` is a HAL function called from the SysTick ISR. We define it again so that it also counts scheduler ticks.
- `uwTick` is the HAL's total time since the MCU started, in ms. Functions such as `HAL_Delay()` read it.

## Task data structure

- `task_entry_t` (a `typedef struct`) is **one row** of the schedule:
  - `id`: identifies the task
  - `period_ticks`: how often the task repeats
  - `offset_ticks`: the first tick at which the task runs
- The task table, `k_task_table`, is an array of `task_entry_t`.
- A task runs when `tick % period_ticks == offset_ticks`.

## Current schedule

| Task | Period | Offset |
|---|---|---|
| BMI088 read | 10 ms | 0 |
| SCH16T read | 10 ms | 0 |
| RM3100 start | 27 ms | 0 |
| MMC5983 start | 27 ms | 0 |
| RM3100 collect | 27 ms | 12 ms |
| MMC5983 collect | 27 ms | 12 ms |
| Temperatures | 1 s | 0 |
| Calibration | 10 ms | 0 |
| Storage | 10 ms | 0 |
| Watchdog | 10 ms | 0 |
