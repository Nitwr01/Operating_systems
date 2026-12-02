# Lab 4 – Processes and Threads

Sources: `Lab04_Processes_and_Threads.pdf` and the email *Assignment – Practice* (Ramil Vəliyev, 17.10.2026)

| File | What it shows |
|---|---|
| `thread_observe.c` | two workers live for 15 s so they can be inspected with `ps -L` / `top -H` |
| `thread_ids.c` | same PID, different thread IDs |
| `two_threads.c` | `sched_yield()` – output order is not fixed |
| `thread_exit.c` | `pthread_exit()` result received by `pthread_join()` |
| `thread_attributes.c` | `pthread_attr_init()` / `pthread_attr_destroy()` |
| `mutex_demo.c` | mutex protects the shared counter (200000) |
| `process_assignment.sh` | assignment: start `sleep 60`, `PID=$!`, `ps`, `kill -TERM`, check status |
| `cpu_utilization.py` | Part C: `U = 1 - p^n` |

## Build & run
```bash
make
./thread_observe &            # Terminal 1
PID=$(pgrep -n thread_observe)
ps -L -p $PID -o pid,tid,stat,comm
top -H -p $PID                # q to quit
./thread_ids; ./two_threads; ./thread_exit; ./thread_attributes; ./mutex_demo
bash process_assignment.sh
python3 cpu_utilization.py
```

## Answers
- **PID vs TID** – all threads of one process share the PID; every thread has its own TID (`ps -L`).
- **pgrep** cannot find the program after it finishes because the process no longer exists.
- **kill -TERM** asks the process to terminate; after it `ps -p $PID` shows no row.
- **pthread_join()** – main waits for the workers; without it, `main` can return and end the whole process before the workers print.
- **pthread_exit()** ends only the calling thread; `exit()`/returning from `main` ends the whole process.
- **sched_yield()** only gives the CPU to another runnable thread – the scheduler decides, so no version guarantees a fixed order.
- **attr** is destroyed after use because it is no longer needed once the thread is created (frees resources).
- **mutex** – expected 200000 (with 200000 iterations per thread: 400000). Without the mutex, `counter++` (read–modify–write) can interleave → race condition, lost updates, smaller result.

### Part C – CPU utilization
1. p = 0.25, n = 4: U = 1 − 0.25⁴ = 1 − 0.00390625 = **0.99609 ≈ 99.6 %**
2. p = 0.6, n = 5: U = 1 − 0.6⁵ = 1 − 0.07776 = **0.92224 ≈ 92.2 %**
