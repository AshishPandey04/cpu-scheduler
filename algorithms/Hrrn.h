#pragma once
#include "../Scheduler.h"
#include <algorithm>

// ============================================================
//  HRRN — Highest Response Ratio Next
//
//  CONCEPT:
//  A smarter non-preemptive algorithm that PREVENTS STARVATION.
//  At each scheduling decision, calculate a "response ratio"
//  for every waiting process and pick the HIGHEST one.
//
//  RESPONSE RATIO FORMULA:
//  RR = (Wait Time + Service Time) / Service Time
//     = 1 + (Wait Time / Service Time)
//
//  WHY THIS IS CLEVER:
//  - Short processes naturally have high ratios (small denominator)
//  - BUT as a long process waits longer, its Wait Time grows,
//    so its ratio INCREASES over time → eventually it gets picked!
//  - This "aging" effect prevents starvation automatically.
//
//  Example:
//  Process A: service=2, waited=0  → ratio = (0+2)/2 = 1.0
//  Process B: service=8, waited=8  → ratio = (8+8)/8 = 2.0  ← picked!
//  Even though B takes longer, it's been waiting so long it wins.
// ============================================================

class HRRN : public Scheduler {
public:

    HRRN() : Scheduler("HRRN") {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        // Track which processes are still waiting to be scheduled
        // bool vector: true = not yet scheduled
        vector<bool> notDone(processes.size(), true);

        int j = 0;      // next process arrival pointer
        int time = 0;   // current clock

        while (time < lastInstant) {

            // Advance arrival pointer
            while (j < (int)processes.size() && processes[j].arrivalTime <= time)
                j++;
            // Now processes[0..j-1] have all arrived

            // Find the process with the HIGHEST response ratio
            // among arrived, not-yet-done processes
            int bestIdx   = -1;
            double bestRR = -1.0;

            for (int i = 0; i < j; i++) {
                if (!notDone[i]) continue;  // Already finished

                int waitTime    = time - processes[i].arrivalTime;
                int serviceTime = processes[i].serviceTime;

                // Response Ratio = (wait + service) / service
                double rr = (waitTime + serviceTime) * 1.0 / serviceTime;

                if (rr > bestRR) {
                    bestRR  = rr;
                    bestIdx = i;
                }
            }

            if (bestIdx == -1) {
                // No process available yet (CPU idle)
                time++;
                continue;
            }

            // Run the selected process to COMPLETION (non-preemptive)
            int arrival = processes[bestIdx].arrivalTime;
            int service = processes[bestIdx].serviceTime;

            // Mark waiting period
            for (int t = arrival; t < time; t++)
                timeline[t][bestIdx] = '.';

            // Mark running period
            for (int t = time; t < time + service; t++)
                timeline[t][bestIdx] = '*';

            processes[bestIdx].finishTime = time + service;
            notDone[bestIdx] = false;   // Mark as done
            time += service;            // Jump forward
        }

        computeStats(processes);
    }
};