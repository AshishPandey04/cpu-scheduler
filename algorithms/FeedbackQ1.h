#pragma once
#include "../Scheduler.h"
#include <queue>
#include <unordered_map>

// ============================================================
//  FEEDBACK QUEUE — FB-1 (quantum = 1 at every level)
//
//  CONCEPT:
//  Multi-level queue where processes MOVE DOWN as they use CPU.
//  - All processes start at priority level 0 (highest priority)
//  - After each quantum (1 unit), if not done → dropped to level+1
//  - New arrivals always enter at level 0
//  - Always run the process at the HIGHEST priority (lowest number)
//
//  VISUALIZING THE QUEUES:
//
//  Level 0 (highest): [new arrivals here] ← always served first
//  Level 1:           [ran once without finishing]
//  Level 2:           [ran twice without finishing]
//  Level 3:           [ran three times...]
//  ...
//
//  SHORT PROCESS: finishes early → never drops far
//  LONG PROCESS:  keeps getting demoted → gets less CPU priority
//
//  This naturally FAVORS SHORT PROCESSES without knowing their
//  service time in advance! (Unlike SPN which requires it)
//
//  KEY DATA STRUCTURE: Min-heap by (priorityLevel, processIndex)
//  Lower priority number = higher urgency = served first
// ============================================================

class FeedbackQ1 : public Scheduler {
public:

    FeedbackQ1() : Scheduler("FB-1") {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        // Min-heap: (priorityLevel, processIndex)
        // Lower priorityLevel = served first
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        // Track remaining service time per process
        unordered_map<int,int> remaining;

        int j = 0;

        // Enqueue processes arriving at time 0
        while (j < (int)processes.size() && processes[j].arrivalTime == 0) {
            pq.push({0, j});
            remaining[j] = processes[j].serviceTime;
            j++;
        }

        for (int time = 0; time < lastInstant; time++) {

            if (!pq.empty()) {
                pair<int, int> top = pq.top();
                int level = top.first;
                int procIdx = top.second;
                pq.pop();

                // Enqueue processes arriving NEXT tick before re-queuing current
                while (j < (int)processes.size() && processes[j].arrivalTime == time + 1) {
                    pq.push({0, j});
                    remaining[j] = processes[j].serviceTime;
                    j++;
                }

                // Run for 1 unit (quantum = 1)
                timeline[time][procIdx] = '*';
                remaining[procIdx]--;

                if (remaining[procIdx] == 0) {
                    // Process finished
                    processes[procIdx].finishTime = time + 1;
                } else {
                    // Not done: demote by 1 level
                    // BUT: if queue is empty (only this process left),
                    // keep same level (no point demoting if no competition)
                    int newLevel = pq.empty() ? level : level + 1;
                    pq.push({newLevel, procIdx});
                }
            }

            // Catch late arrivals when CPU was idle
            while (j < (int)processes.size() && processes[j].arrivalTime == time + 1) {
                pq.push({0, j});
                remaining[j] = processes[j].serviceTime;
                j++;
            }
        }

        fillWaitTime(processes, lastInstant);
        computeStats(processes);
    }
};