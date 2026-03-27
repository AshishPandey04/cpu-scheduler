#pragma once

#include <vector>
#include <string>
#include "Process.h"
using namespace std;

// ============================================================
//  THE TIMELINE
//
//  Before we define Scheduler, understand what it produces:
//  A 2D grid called "timeline"
//
//  timeline[time][processIndex] = one of:
//    '*'  → process is RUNNING at this time unit
//    '.'  → process is WAITING (arrived but not running)
//    ' '  → process hasn't arrived yet
//
//  Example with 3 processes over 6 time units:
//
//       t=0  t=1  t=2  t=3  t=4  t=5
//  A  [  *    *    *    ' '  ' '  ' ' ]
//  B  [  ' '  .    .    *    *    ' ' ]
//  C  [  ' '  ' '  ' '  ' '  .    *  ]
//
//  This gets printed as the Gantt chart.
// ============================================================

// ============================================================
//  WHAT IS AN ABSTRACT CLASS?
//
//  An abstract class is a class that:
//  1. Cannot be instantiated directly (you can't do: Scheduler s;)
//  2. Defines a CONTRACT — a set of methods every subclass MUST implement
//  3. Can have some real implemented methods (shared by all subclasses)
//
//  It's a blueprint, not a building.
// ============================================================

class Scheduler {

public:

    // ---- Identity ----
    string name;       // e.g. "FCFS", "RR-4", "SPN"
    int quantum;       // Time quantum (used by RR, FB, Aging). Default = -1 (unused)

    // ---- The Timeline ----
    // vector<vector<char>> is a 2D grid:
    //   outer vector = time slots (rows)
    //   inner vector = one slot per process (columns)
    vector<vector<char>> timeline;

    // ============================================================
    //  CONSTRUCTOR
    //  Scheduler(name, quantum) stores the algorithm's name/quantum.
    //  quantum has a default value of -1 meaning "not applicable"
    // ============================================================
    Scheduler(string name, int quantum = -1)
        : name(name), quantum(quantum)
    {}

    // ============================================================
    //  WHAT IS A VIRTUAL FUNCTION?
    //
    //  Normally in C++, which function gets called depends on the
    //  TYPE of the pointer/variable, not the actual object.
    //
    //  Example WITHOUT virtual:
    //    Scheduler* s = new FCFS();
    //    s->run(...);   ← calls Scheduler::run, NOT FCFS::run  ❌
    //
    //  Example WITH virtual:
    //    Scheduler* s = new FCFS();
    //    s->run(...);   ← calls FCFS::run correctly  ✅
    //
    //  "virtual" tells C++: "look at the ACTUAL object, not the pointer type"
    //  This is called DYNAMIC DISPATCH or RUNTIME POLYMORPHISM.
    // ============================================================

    // ============================================================
    //  WHAT IS A PURE VIRTUAL FUNCTION?
    //
    //  virtual void run(...) = 0;
    //                        ^^^
    //  The "= 0" makes it PURE virtual. This means:
    //  1. Scheduler has NO implementation for run() — it's intentionally empty
    //  2. Any subclass (FCFS, RR, etc.) MUST implement run() or it won't compile
    //  3. This is what makes Scheduler an "abstract class"
    //
    //  Think of it as: "I declare that all schedulers CAN run,
    //  but I don't know HOW each one runs — that's their job."
    // ============================================================

    virtual void run(vector<Process>& processes, int lastInstant) = 0;
    //       ↑           ↑                                         ↑
    //    virtual    processes passed                           pure virtual
    //               by reference so                           (subclass MUST
    //               we can modify them                         implement this)

    // ============================================================
    //  WHY PASS BY REFERENCE (vector<Process>&) ?
    //
    //  If we passed by value:  run(vector<Process> processes)
    //    → C++ copies the entire vector. Wasteful.
    //    → Changes inside run() don't affect the original. Bad.
    //
    //  If we pass by reference: run(vector<Process>& processes)
    //    → No copy. The function works on the ORIGINAL vector.
    //    → Changes (like setting finishTime) persist after run() ends.
    //    → This is the correct approach here.
    // ============================================================

    // ---- Shared helper: initialize the timeline grid ----
    // Every subclass needs this, so we implement it once here.
    void initTimeline(int lastInstant, int processCount) {
        // Resize outer vector to lastInstant rows
        timeline.assign(lastInstant, vector<char>(processCount, ' '));
        //               ↑                                        ↑
        //         lastInstant rows               fill with ' ' (not arrived)
    }

    // ---- Shared helper: fill in waiting periods ----
    // After a preemptive algorithm marks '*' for running slots,
    // this fills '.' for all slots between arrival and finish
    // that weren't marked '*'
    void fillWaitTime(vector<Process>& processes, int lastInstant) {
        (void)lastInstant;
        for (int i = 0; i < (int)processes.size(); i++) {
            int arrival = processes[i].arrivalTime;
            int finish  = processes[i].finishTime;
            for (int t = arrival; t < finish; t++) {
                if (timeline[t][i] != '*')
                    timeline[t][i] = '.';
            }
        }
    }

    // ---- Shared helper: compute final stats ----
    // Called after algorithm sets finishTime for each process
    void computeStats(vector<Process>& processes) {
        for (auto& p : processes) {
            p.turnAroundTime = p.finishTime - p.arrivalTime;
            p.normTurn       = (float)p.turnAroundTime / p.serviceTime;
        }
    }

    // ============================================================
    //  VIRTUAL DESTRUCTOR — Important C++ rule!
    //
    //  When you delete a subclass object via a base class pointer,
    //  C++ needs a virtual destructor to call the RIGHT destructor.
    //  Without it, only ~Scheduler() runs, not ~FCFS() — memory leak!
    //
    //  Rule of thumb: if a class has ANY virtual function,
    //  give it a virtual destructor.
    // ============================================================
    virtual ~Scheduler() {}
};