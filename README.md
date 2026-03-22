# Real-Time Scheduling Simulator (EDF & RMS in C)

This project contains a simple, dependency-free C simulator for Earliest Deadline First (EDF) and Rate Monotonic Scheduling (RMS) algorithms.

It calculates the hyperperiod, system utilization, simulates the scheduling of periodic tasks over time dynamically based on standard input, and generates a textual timeline. It also checks for and reports any missed deadlines.

## Prerequisites

- **GCC Compiler** (or any standard C compiler)

## How to Clone and Compile

1. **Clone the repository** to your local machine:
   ```bash
   git clone <repository_url>
   cd scheduler_simulator
   ```

2. **Compile the simulator**:
   ```bash
   gcc scheduler.c -o scheduler
   ```

## How to Run

1. **Run the executable**:
   ```bash
   ./scheduler
   ```

2. **Provide dynamic inputs**:
   The program will interactively ask you for the number of tasks, and for each task:
   - Name (e.g., T1)
   - Execution Time (C)
   - Period / Deadline (T)
   
   Finally, it will ask for the Total Simulation Time (enter 0 to simulate for exactly one hyperperiod).

## Example Interactive Session

```text
Enter number of periodic tasks: 3

--- Task 1 Details ---
Name (e.g., T1): T1
Execution Time (C): 3
Period/Deadline (T): 20

--- Task 2 Details ---
Name (e.g., T1): T2
Execution Time (C): 2
Period/Deadline (T): 5

--- Task 3 Details ---
Name (e.g., T1): T3
Execution Time (C): 2
Period/Deadline (T): 10

Calculated Hyperperiod (LCM): 20
Enter simulation duration (0 to use Hyperperiod): 0

[System Configuration]
Number of tasks: 3
System Utilization: 75.00%
Hyperperiod: 20
Simulation Time: 20
-----------------------------------
Task T1: C=3, T=20, D=20
Task T2: C=2, T=5, D=5
Task T3: C=2, T=10, D=10

=======================================
[RMS Scheduling Results]
=======================================
Start |   End | Task scheduled 
-----------------------------------
    0 |     2 | T2             
    2 |     4 | T3             
    4 |     5 | T1             
...
```

## Scheduling Algorithms Implemented

- **RMS (Rate Monotonic Scheduling)**: A static-priority algorithm where tasks with shorter periods are given higher priority.
- **EDF (Earliest Deadline First)**: A dynamic-priority algorithm where the job with the closest absolute deadline is given highest priority.
