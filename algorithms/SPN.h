#pragma once
#include "../Scheduler.h"
#include <queue>
#include <vector>

// ============================================================
//  SPN — Shortest Process Next (also called SJF: Shortest Job First)
//
//  CONCEPT:
//  Among all AVAILABLE processes, always pick the one with the
//  SHORTEST service time. Run it to completion (non-preemptive).
//
//  REAL WORLD ANALOGY: Express checkout lane.
//  The person with fewest items goes first.
//
//  KEY DATA STRUCTURE: Min-Heap (priority_queue)
//  Always gives us the shortest process in O(log n) time.
//
//  ADVANTAGE: Minimizes average waiting time (provably optimal
//  among non-preemptive algorithms)
//
//  DISADVANTAGE:
//  - Requires knowing service time in advance (not always realistic)
//  - Can STARVE long processes if short ones keep arriving
//  - "Starvation": a process waits forever because others keep
//    jumping ahead of it
// ============================================================

class SPN : public Scheduler {
public:

    SPN() : Scheduler("SPN") {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        // ============================================================
        //  MIN-HEAP stores: pair<int, int> = (serviceTime, processIndex)
        //
        //  priority_queue by default is a MAX-heap.
        //  To make a MIN-heap, we use: greater<pair<int,int>>
        //  This ensures the process with SMALLEST serviceTime is on top.
        //
        //  Why pair? Because we need BOTH the key (serviceTime for sorting)
        //  AND the value (processIndex to identify which process).
        // ============================================================
        priority_queue<
            pair<int,int>,           // (serviceTime, processIndex)
            vector<pair<int,int>>,   // underlying container
            greater<pair<int,int>>   // min-heap: smallest on top
        > pq;

        int j = 0;     // tracks next process to potentially enqueue
        int time = 0;  // current clock

        while (time < lastInstant) {

            // Enqueue all processes that have arrived by 'time'
            while (j < (int)processes.size() && processes[j].arrivalTime <= time) {
                pq.push({processes[j].serviceTime, j});
                j++;
            }

            if (pq.empty()) {
                // CPU is idle — no process available yet, advance time
                time++;
                continue;
            }

            // Pick the shortest available process (C++11-compatible unpack)
            pair<int, int> top = pq.top();
            int serviceTime = top.first;
            int procIdx = top.second;
            pq.pop();

            int arrival = processes[procIdx].arrivalTime;

            // Mark waiting period (arrival → time)
            for (int t = arrival; t < time; t++)
                timeline[t][procIdx] = '.';

            // Mark running period (time → time + serviceTime)
            for (int t = time; t < time + serviceTime; t++)
                timeline[t][procIdx] = '*';

            // Record finish and jump time forward
            processes[procIdx].finishTime = time + serviceTime;
            time += serviceTime;
            // ↑ SPN is non-preemptive: we jump time forward by the full
            //   service time. No need to simulate tick by tick.
        }

        computeStats(processes);
    }
};