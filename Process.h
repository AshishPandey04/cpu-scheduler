#pragma once   // Means: "only include this file once, even if #included multiple times"
               // It prevents duplicate definition errors

#include <string>
using namespace std;

// ============================================================
//  WHAT IS A STRUCT?
//  A struct is a way to group related variables under one name.
//  Think of it as a "template" for creating objects.
//  struct vs class: In C++, they're almost identical.
//  The only difference: struct members are PUBLIC by default,
//  class members are PRIVATE by default.
//  For plain data containers like this, struct is preferred.
// ============================================================

struct Process {

    // ---- IDENTITY ----
    string name;          // e.g. "A", "B", "P1"

    // ---- INPUT DATA (given to us) ----
    int arrivalTime;      // When the process enters the ready queue
    int serviceTime;      // Total CPU time it needs (also called burst time)
    int priority;         // Used only by Aging algorithm (higher = more important)

    // ---- RESULTS (we calculate these) ----
    int finishTime;       // When the process fully completes
    int turnAroundTime;   // finishTime - arrivalTime
                          // = total time from arrival to completion
    float normTurn;       // turnAroundTime / serviceTime
                          // = 1.0 means perfect (no waiting at all)
                          // = 2.0 means waited as long as it worked
                          // Lower is better!

    // ---- RUNTIME STATE (used during simulation) ----
    int remainingTime;    // Tracks how much CPU time is still needed
                          // Starts = serviceTime, counts down to 0
                          // Used by preemptive algorithms (SRT, RR, FB)

    // ============================================================
    //  WHAT IS A CONSTRUCTOR?
    //  A constructor is a special function that runs automatically
    //  when you create an object.
    //  It "constructs" (initializes) the object with starting values.
    //
    //  Without a constructor, variables would hold garbage values!
    //
    //  Syntax:  StructName(parameters) : member(value), member(value) {}
    //  The part after ':' is called the "initializer list" - it's the
    //  most efficient way to set member variables.
    // ============================================================

    // Constructor: called when we do Process p("A", 0, 3, 0);
    Process(string name, int arrivalTime, int serviceTime, int priority = 0)
        : name(name),
          arrivalTime(arrivalTime),
          serviceTime(serviceTime),
          priority(priority),
          finishTime(0),        // Result fields start at 0
          turnAroundTime(0),    // We haven't calculated them yet
          normTurn(0.0f),
          remainingTime(serviceTime)  // Starts equal to serviceTime
    {}

    // ============================================================
    //  WHY priority = 0 ?
    //  That's a "default argument". If you don't pass a priority,
    //  it automatically uses 0. So both of these work:
    //    Process("A", 0, 3)      ← priority defaults to 0
    //    Process("A", 0, 3, 5)   ← priority = 5
    // ============================================================

    // A helper method to reset results between algorithm runs
    // (we run multiple algorithms on the same set of processes)
    void reset() {
        finishTime    = 0;
        turnAroundTime = 0;
        normTurn      = 0.0f;
        remainingTime = serviceTime;  // Re-arm for next simulation
    }
};