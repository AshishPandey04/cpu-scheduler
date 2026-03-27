#pragma once
#include "../Scheduler.h"

// ============================================================
//  FCFS — First Come First Serve
//
//  CONCEPT:
//  The simplest scheduling algorithm.
//  Processes are served in the ORDER they arrive.
//  Once a process starts, it runs to COMPLETION (non-preemptive).
//
//  REAL WORLD ANALOGY: A queue at a bank.
//  Whoever arrives first gets served first. No cutting in line.
//
//  DRAWBACK: "Convoy Effect"
//  If a long process arrives first, all short ones wait behind it.
//  Example: Process of 20 units arrives before one of 1 unit.
//  The short one waits 20 units even though it only needs 1!
// ============================================================

class FCFS : public Scheduler {
//            ↑
//      "public Scheduler" means FCFS INHERITS from Scheduler
//      It gets all of Scheduler's methods (initTimeline, etc.)
//      and MUST implement run() because it's pure virtual

public:

    // Constructor: just passes name to Scheduler's constructor
    // The ": Scheduler("FCFS")" part is calling the PARENT constructor
    FCFS() : Scheduler("FCFS") {}

    // ============================================================
    //  "override" keyword:
    //  Tells the compiler: "I am intentionally overriding a
    //  virtual function from the base class."
    //  If you mistype the function name, compiler catches it. ✅
    //  Without override, a typo silently creates a NEW function. ❌
    // ============================================================
    void run(vector<Process>& processes, int lastInstant) override {

        // Step 1: Initialize the timeline grid with spaces
        initTimeline(lastInstant, processes.size());

        // 'time' tracks the current clock position
        // Starts at the arrival time of the FIRST process
        // (there might be idle time before first process arrives)
        int time = processes[0].arrivalTime;

        // Step 2: Go through each process IN ORDER (they're pre-sorted by arrival)
        for (int i = 0; i < (int)processes.size(); i++) {

            int arrival  = processes[i].arrivalTime;
            int service  = processes[i].serviceTime;

            // ---- Mark WAITING period ----
            // From arrival to when CPU is free, process is waiting
            for (int t = arrival; t < time; t++)
                timeline[t][i] = '.';

            // ---- Mark RUNNING period ----
            // Process runs from 'time' for 'service' units
            for (int t = time; t < time + service; t++)
                timeline[t][i] = '*';

            // ---- Record finish time ----
            processes[i].finishTime = time + service;

            // ---- Advance the clock ----
            time += service;
        }

        // Step 3: Calculate turnaround and normalized turnaround
        // (inherited from Scheduler base class)
        computeStats(processes);
    }
};