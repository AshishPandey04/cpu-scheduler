# CPU Scheduler Simulator (C++)

A simple CPU scheduling simulator in C++ with:
- multiple scheduling algorithms
- timeline-based simulation
- automatic stats calculation
- HTML Gantt chart export

The program reads process input from terminal, runs selected algorithms, and generates `gantt_report.html`.

---

## Features

- Process model: `name`, `arrival`, `service`, optional `priority`
- Supported algorithms:
  - `FCFS`
  - `SPN`
  - `SRT`
  - `HRRN`
  - `FB-1`
  - `FB-2I`
  - `RR-q` (Round Robin with quantum `q`)
  - `AGING-q` (Aging with quantum `q`)
- Result metrics per process:
  - Finish time
  - Turnaround time
  - Normalized turnaround
- Visual report:
  - Colored Gantt chart
  - Per-algorithm stats table
  - Average stats

---

## Project Structure

- `main.cpp` - input + run flow
- `Simulator.h` - orchestration layer (load, select algorithms, run, collect results)
- `HTMLExporter.h` - exports results to HTML report
- `Scheduler.h` - abstract base scheduler + shared helpers
- `Process.h` - process data model
- `algorithms/` - algorithm implementations
  - `FCFS.h`
  - `RoundRobin.h`
  - `SPN.h`
  - `SRT.h`
  - `Hrrn.h`
  - `FeedbackQ1.h`
  - `FeedbackQ2i.h`
  - `Aging.h`
- `makefile` - build/run/clean shortcuts

---

## Build and Run

### Option A: Using Make

```bash
make
make run
```

Clean:

```bash
make clean
```

### Option B: Direct g++

```bash
g++ -std=c++11 -Wall -Wextra -O2 main.cpp -o scheduler.exe
.\scheduler.exe
```

---

## Input Format

When you run the program, it asks for:

1. **Process count**
2. **Each process line** as:

```text
name arrival service [priority]
```

`priority` is optional (used by Aging).

3. **Algorithms CSV**, for example:

```text
FCFS,RR-2,SPN,SRT,HRRN,FB-1,FB-2I,AGING-1
```

4. **Last instant**
- Enter `0` for auto-horizon
- Or enter a fixed integer timeline length

---

## Example Run

Input:

```text
Process count: 2
A 0 4
B 1 3
Algorithms CSV: FCFS,RR-2
Last instant: 0
```

Output:
- `gantt_report.html` generated in project root

Open it in your browser to see charts and stats.

---

## Notes

- The report file is overwritten each run by default.
- You do not need to delete `gantt_report.html` manually before rerunning.
- If `make` is not available in your terminal, use direct `g++` commands.

---

## License

This project is for educational use. Add your preferred license if needed.
