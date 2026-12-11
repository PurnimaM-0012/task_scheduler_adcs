# Debug log

## 2026-12-11: step 1, scheduler tick

Added to `Core/Src/main.c`: `TICK_MS`, tick counters, `HAL_IncTick`,
`tick_pending`, main loop with `__WFI`.

Checked
- arm-none-eabi-gcc 14.3, `-O2 -Wall -Wextra -Werror -Wconversion`: `main.c`
  clean. Whole project links; `HAL_IncTick` is the version from `main.c`.
- PC test (temporary, GCC 13): one tick per 10 calls; 1000 ticks in 10000 ms;
  late ticks are handled one by one.

Not checked
- Not run on hardware.

Open
- Clock is the internal 4 MHz MSI, so 10 ms is approximate.

## 2026-12-11: step 2, task table

Added: `task_id_t`, `task_entry_t`, period constants, `k_task_table`,
`schedule_is_valid` (called before the main loop).

Checked: `-Wall -Wextra -Werror -Wconversion` clean; project links; PC test
(temporary): table valid, 1000 gyro and 10 magnetometer/temperature releases in
1000 ticks.

Not checked: not run on hardware.

## 2026-12-11: step 3, dispatcher

Added: empty task functions, `run_task`, `run_tick`, `g_task_runs`. Renamed the
gyro tasks to READ. Removed the master link task for now.

Checked: `-Wall -Wextra -Werror -Wconversion` clean; project links; PC test
(temporary): run counts and run order over 1000 ticks.

Not checked: not run on hardware.
