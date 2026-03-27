#pragma once
#include "../Scheduler.h"
#include <algorithm>

// ============================================================
//  AGING
//
//  CONCEPT:
//  A priority-based algorithm that PREVENTS STARVATION by
//  gradually increasing the priority of waiting processes.
//
//  RULES:
//  - Each process has an initial priority (read from input)
//  - At every scheduling decision:
//    → The RUNNING process: priority RESETS to its original value
//    → All WAITING processes: priority INCREMENTS by 1
//  - Always run the process with the HIGHEST current priority
//  - Run for 'quantum' ticks, then re-evaluate
//
//  WHY THIS PREVENTS STARVATION:
//  Even if a process starts with low priority (say 1),
//  after waiting long enough its priority grows to match
//  high-priority processes → eventually gets CPU time.
//
//  REAL WORLD: Used in Windows NT scheduler, many RTOS systems.
//
//  NOTE: In our input format, for the Aging algorithm
//  the "service time" field is repurposed as "initial priority"
// ============================================================

class Aging : public Scheduler {
public:

    Aging(int quantum) : Scheduler("Aging", quantum) {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        // ============================================================
        //  We maintain a working list of tuples:
        //  (currentPriority, processIndex, totalWaitTime)
        //
        //  currentPriority starts = process.priority (original)
        //  and changes every tick based on the aging rules.
        // ============================================================
        struct AgingEntry {
            int currentPriority;
            int processIndex;
            int waitTime;
        };

        vector<AgingEntry> active;  // Currently arrived processes
        int j = 0;
        int currentProcess = -1;   // Index of currently running process

        for (int time = 0; time < lastInstant; time++) {

            // Add newly arrived processes
            while (j < (int)processes.size() && processes[j].arrivalTime <= time) {
                active.push_back({processes[j].priority, j, 0});
                j++;
            }

            if (active.empty()) continue;

            // ---- AGING STEP ----
            // Update priorities: running process resets, waiting processes age up
            for (auto& entry : active) {
                if (entry.processIndex == currentProcess) {
                    // Running process: reset to original priority
                    entry.currentPriority = processes[currentProcess].priority;
                    entry.waitTime = 0;
                } else {
                    // Waiting process: age up by 1
                    entry.currentPriority++;
                    entry.waitTime++;
                }
            }

            // Sort by currentPriority DESCENDING (highest priority first)
            sort(active.begin(), active.end(),
                [](const AgingEntry& a, const AgingEntry& b) {
                    return a.currentPriority > b.currentPriority;
                    //  ↑ Lambda function: inline anonymous comparator
                    //  Syntax: [capture](params) { return expr; }
                    //  [] means no outside variables are captured
                });

            // Pick the highest priority process
            currentProcess = active[0].processIndex;

            // Run for 'quantum' ticks
            int q = quantum;
            while (q-- && time < lastInstant) {
                timeline[time][currentProcess] = '*';
                time++;
            }
            time--;  // Compensate for last increment
        }

        fillWaitTime(processes, lastInstant);

        // For Aging, finishTime = last time we marked '*' + 1
        // We compute it from the timeline
        for (int i = 0; i < (int)processes.size(); i++) {
            for (int t = lastInstant - 1; t >= 0; t--) {
                if (timeline[t][i] == '*') {
                    processes[i].finishTime = t + 1;
                    break;
                }
            }
        }

        computeStats(processes);
    }
};