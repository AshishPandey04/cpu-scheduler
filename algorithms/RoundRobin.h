#pragma once
#include "../Scheduler.h"
#include <queue>

// ============================================================
//  ROUND ROBIN (RR)
//
//  CONCEPT:
//  Every process gets a fixed "quantum" of CPU time.
//  If it doesn't finish within the quantum → preempted (paused),
//  sent to the BACK of the queue, next process gets its turn.
//
//  REAL WORLD ANALOGY: Taking turns in a board game.
//  Everyone gets equal time. If you're not done, you wait again.
//
//  KEY DATA STRUCTURE: Queue (FIFO)
//  New arrivals and preempted processes join the back.
//  Always serve the front.
//
//  TRADEOFF:
//  Small quantum → more responsive but high context-switch overhead
//  Large quantum → approaches FCFS behavior
// ============================================================

class RoundRobin : public Scheduler {
public:

    // Constructor receives quantum and passes it to Scheduler
    // "RR-" + quantum becomes the name e.g. "RR-4"
    RoundRobin(int quantum) : Scheduler("RR-" + to_string(quantum), quantum) {}

    void run(vector<Process>& processes, int lastInstant) override {

        initTimeline(lastInstant, processes.size());

        // Ready queue holds process indices (FIFO order)
        queue<int> q;

        int j = 0;  // Index to track which processes have arrived

        // Enqueue any processes that arrive at time 0
        while (j < (int)processes.size() && processes[j].arrivalTime == 0) {
            q.push(j);
            j++;
        }

        int currentQuantum = quantum;  // Countdown for current time slice

        for (int time = 0; time < lastInstant; time++) {

            if (!q.empty()) {
                int procIdx = q.front();

                // Run this process for 1 unit
                timeline[time][procIdx] = '*';
                processes[procIdx].remainingTime--;  // Remaining CPU for this process
                currentQuantum--; // Decrement current quantum slice

                // Enqueue newly arrived processes BEFORE deciding what to do
                // (They arrived at time+1, which is NEXT tick)
                while (j < (int)processes.size() && processes[j].arrivalTime == time + 1) {
                    q.push(j);
                    j++;
                }

                bool quantumExpired  = (currentQuantum == 0);
                bool processFinished = (processes[procIdx].remainingTime == 0);

                if (processFinished) {
                    // Process is done — record stats, remove from queue
                    processes[procIdx].finishTime = time + 1;
                    q.pop();
                    currentQuantum = quantum;  // Reset quantum for next process

                } else if (quantumExpired) {
                    // Not done but quantum used up — re-enqueue at the back
                    q.pop();
                    q.push(procIdx);
                    currentQuantum = quantum;  // Reset quantum
                }
                // If neither: process still running, quantum still has time left
            }

            // Check for late arrivals even when queue is empty (CPU was idle)
            while (j < (int)processes.size() && processes[j].arrivalTime == time + 1) {
                q.push(j);
                j++;
            }
        }

        fillWaitTime(processes, lastInstant);
        computeStats(processes);
    }
};