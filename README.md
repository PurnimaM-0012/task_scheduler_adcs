# task_scheduler_adcs
Implementing a time triggered cooperative scheduler.
This runs tasks in a fixed order and runs the sequence every time the scheduler timer elapses.
The time chosen is usually the greatest common divider of the periods of all the tasks.
In this 10ms was chosen (gyro=10ms, mag=1s 10ms was the hcf hence chosen as the scheduler tick).
A scheduler can be viewed as a timer interrupt service routine shared by all the tasks. 
Components of a task scheduler:
Scheduler data structure (a user defined data structure which is a collection of all the relevant information about the task)
Initialization function (sets up the timer interrupt that decides when a new task runs)
Interrupt service routine
A function that adds tasks to the scheduler
A dispatcher function that leads to the execution of tasks
tick=one period of a timer
__WFI- wait for interrupt, stops the processor till it receives an interrupt to save power.
We use the systems SysTick interrupt which fires every 1ms and the counter which counts resets after 10 and can be read by the main loop which runs the dispatcher function in case the counter has reached 10 and pending tasks remain.
10 systick counts is equivalent to 10ms, which is so far the fastest rate of all the tasks (gyro runs at 100hz, and every 10ms a new sample must be read).
HAL_IncTick is a HAL function inside the SysTick ISR which we define again to maintain the count of the ticks. (uwTick keeps track of the total time elapsed in ms since the start of the mcu and is read by functions like HAL_Delay()).
The task data structure is represented using typedef struct task_entry_t which has the task_id to identify the task, period which tells us how often the task repeats and offset which tells that first tick at which the given task runs.
The task table is an array of task_entry_t elements.
