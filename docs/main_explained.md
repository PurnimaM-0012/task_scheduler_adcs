# Scheduler in `Core/Src/main.c`, explained step by step

(No MATLAB counterpart for this module.)

## Step 1: the tick

```
SysTick, every 1 ms -> HAL_IncTick -> every time: g_tick_count++
main loop           -> tick_pending()?  yes: (step 3 runs tasks)   no: __WFI()
```

| Line | Meaning |
|---|---|
| `#include <stdbool.h>` | Gives the `bool`, `true`, `false` names |
| `#define TICK_MS (1U)` | One scheduler tick is 1 ms; `U` means unsigned |
| `static volatile uint32_t g_tick_count;` | Ticks since power-on. `volatile`: an interrupt changes it, so re-read it every time. `static`: visible only in this file, starts at 0 |
| `static uint32_t g_ticks_handled;` | How many ticks the main loop has dealt with |
| `void HAL_IncTick(void)` | The HAL defines this as "weak", so our version replaces it. The SysTick handler calls it every 1 ms |
| `static uint32_t ms_in_tick = 0U;` | `static` inside a function: keeps its value between calls |
| `uwTick += (uint32_t)uwTickFreq;` | The HAL's own millisecond count; without it `HAL_Delay` and timeouts stop working |
| `ms_in_tick += ...` | Count milliseconds inside the current tick |
| `if (ms_in_tick >= TICK_MS)` | 1 ms has passed: restart the count and add one tick |
| `static bool tick_pending(void)` | Asks whether there is an unhandled tick |
| `if (g_tick_count != g_ticks_handled)` | `!=` still works when the counter wraps round |
| `g_ticks_handled++;` | Takes one tick at a time, so late ticks are not forgotten |
| `__WFI();` | "Wait for interrupt": the CPU sleeps until the next interrupt (at most 1 ms) |

Only the interrupt writes `g_tick_count` and only the main loop writes
`g_ticks_handled`, so no protection is needed.

## Step 2: the task table
Data only; nothing runs yet (the dispatcher is step 3).

| Code | Purpose |
|---|---|
| `typedef enum { ... } task_id_t;` | Gives each task a number, 0, 1, 2 ... in run order |
| `TASK_COUNT` | Last entry, so it equals the number of tasks |
| `typedef struct { ... } task_entry_t;` | One row: task, period, offset |
| `PERIOD_100HZ (10U / TICK_MS)` | 10 ms converted to ticks (10) |
| `PERIOD_1HZ (1000U / TICK_MS)` | 1000 ms converted to ticks (1000) |
| `PERIOD_MAG (27U / TICK_MS)` | Magnetometers: 27 ms (27 ticks), 37.04 Hz |
| `MAG_COLLECT_OFFSET (12U / TICK_MS)` | Collect 12 ms after starting (12) |
| `_Static_assert(...)` | The build fails if `TICK_MS` cannot make 10, 27 or 12 ms exactly |
| `static const ... k_task_table[TASK_COUNT]` | The schedule; `const` keeps it in flash and read-only |
| `schedule_is_valid()` | Start-up check: rows in order, period not 0, offset below period |
| `Error_Handler()` | Stops the program if the table is wrong |

A task is due when `tick % period == offset`.
Temperatures at 1 Hz and the 12 ms magnetometer wait are assumptions.

## Step 3: the dispatcher
| Code | Purpose |
|---|---|
| `task_..._()` functions | One empty function per task, filled in later |
| `run_task(id)` | `switch` that calls the function for a task ID |
| `run_tick(tick)` | Walks the table in order; runs a row when `tick % period == offset` |
| `g_task_runs[]` | Run count per task, to watch in the debugger |
| `run_tick(g_ticks_handled - 1U)` | `tick_pending` has already counted this tick, so subtract 1: the first tick is 0 |

Changed in this step: gyro tasks renamed to `..._READ`; master link task removed
for now (it must come back when the SPI link to the master is defined).

Update: `TEMP_OFFSET` removed; temperatures now run on offset 0.
