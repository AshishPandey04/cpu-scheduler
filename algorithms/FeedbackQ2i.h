#pragma once
#include "../Scheduler.h"
#include <queue>
#include <unordered_map>
#include <cmath>

// ============================================================
//  FEEDBACK QUEUE — FB-2i (quantum doubles at each level)
//
//  SAME IDEA AS FB-1 but quantum GROWS exponentially:
//  Level 0 → quantum = 2^0 = 1
//  Level 1 → quantum = 2^1 = 2
//  Level 2 → quantum = 2^2 = 4
//  Level 3 → quantum = 2^3 = 8
//
//  WHY IS THIS BETTER THAN FB-1?
//  In FB-1, a long process that sinks to level 10 still only
//  gets 1 unit at a time. Very inefficient.
//
//  In FB-2i, deeper levels get LARGER quanta:
//  - Short processes: finish at level 0 or 1 quickly
//  - Long processes: sink deeper BUT get bigger chunks of CPU
//    → Less context-switching overhead for long processes
//
//  This is how REAL operating systems work (e.g., Linux CFS
//  uses a similar exponential aging concept)
// ============================================================

class FeedbackQ2i : public Scheduler {
public:

    FeedbackQ2i() : Scheduler("FB-2i") {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        unordered_map<int,int> remaining;
        int j = 0;

        while (j < (int)processes.size() && processes[j].arrivalTime == 0) {
            pq.push({0, j});
            remaining[j] = processes[j].serviceTime;
            j++;
        }

        for (int time = 0; time < lastInstant; time++) {

            if (pq.empty()) {
                // Enqueue any process arriving now
                while (j < (int)processes.size() && processes[j].arrivalTime <= time + 1) {
                    pq.push({0, j});
                    remaining[j] = processes[j].serviceTime;
                    j++;
                }
                continue;
            }

            pair<int, int> top = pq.top();
            int level = top.first;
            int procIdx = top.second;
            pq.pop();

            // Enqueue new arrivals
            while (j < (int)processes.size() && processes[j].arrivalTime <= time + 1) {
                pq.push({0, j});
                remaining[j] = processes[j].serviceTime;
                j++;
            }

            // Quantum at this level = 2^level
            int currentQuantum = (int)pow(2, level);

            // Run for up to currentQuantum ticks (or until done)
            int ranFor = 0;
            while (ranFor < currentQuantum && remaining[procIdx] > 0 && time < lastInstant) {
                timeline[time][procIdx] = '*';
                remaining[procIdx]--;
                ranFor++;
                time++;
            }
            time--;  // Compensate for the loop's last increment

            if (remaining[procIdx] == 0) {
                // Finished
                processes[procIdx].finishTime = time + 1;
            } else {
                // Demote to next level
                int newLevel = pq.empty() ? level : level + 1;
                pq.push({newLevel, procIdx});
            }
        }

        fillWaitTime(processes, lastInstant);
        computeStats(processes);
    }
};