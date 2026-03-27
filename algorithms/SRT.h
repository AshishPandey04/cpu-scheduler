#pragma once
#include "../Scheduler.h"
#include <queue>

// ============================================================
//  SRT — Shortest Remaining Time
//
//  CONCEPT:
//  This is the PREEMPTIVE version of SPN.
//  At every single time tick, pick the process with the LEAST
//  remaining time. If a new process arrives with less remaining
//  time than the current one → PREEMPT (interrupt) the current one.
//
//  DIFFERENCE FROM SPN:
//  SPN: picks shortest JOB at start, runs to completion
//  SRT: picks shortest REMAINING time every tick, can interrupt
//
//  EXAMPLE:
//  t=0: Process A arrives (service=5) → starts running
//  t=2: Process B arrives (service=2) → B has less remaining!
//       A is preempted! B runs instead.
//  t=4: B finishes → A resumes with 3 remaining
//
//  ADVANTAGE: Even better average wait time than SPN
//  DISADVANTAGE: High overhead from constant context switching
//                Still suffers from starvation
// ============================================================

class SRT : public Scheduler {
public:

    SRT() : Scheduler("SRT") {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        // Min-heap by REMAINING time (not service time!)
        // pair = (remainingTime, processIndex)
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        int j = 0;

        // ============================================================
        //  TICK-BY-TICK simulation (unlike SPN which jumps forward)
        //  Because preemption can happen at ANY tick, we must check
        //  every single time unit.
        // ============================================================
        for (int time = 0; time < lastInstant; time++) {

            // Add processes arriving exactly at this time
            while (j < (int)processes.size() && processes[j].arrivalTime == time) {
                pq.push({processes[j].serviceTime, j});
                j++;
            }

            if (pq.empty()) continue;  // CPU idle

            // Get process with shortest remaining time (C++11-compatible unpack)
            pair<int, int> top = pq.top();
            int remTime = top.first;
            int procIdx = top.second;
            pq.pop();

            // Run it for exactly 1 tick
            timeline[time][procIdx] = '*';

            if (remTime == 1) {
                // Process finishes this tick
                processes[procIdx].finishTime = time + 1;
            } else {
                // Still has work left → re-enqueue with decremented remaining time
                pq.push({remTime - 1, procIdx});
            }
        }

        fillWaitTime(processes, lastInstant);
        computeStats(processes);
    }
};