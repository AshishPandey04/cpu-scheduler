#pragma once

#include <algorithm>
#include <cctype>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Process.h"
#include "Scheduler.h"

#include "algorithms/FCFS.h"
#include "algorithms/RoundRobin.h"
#include "algorithms/SPN.h"
#include "algorithms/SRT.h"
#include "algorithms/Hrrn.h"
#include "algorithms/FeedbackQ1.h"
#include "algorithms/FeedbackQ2i.h"
#include "algorithms/Aging.h"

using namespace std;

struct SimulationResult {
    string algorithmName;
    int quantum;
    vector<Process> processes;
    vector<vector<char>> timeline;
};

class Simulator {
private:
    vector<Process> baseProcesses;
    vector<unique_ptr<Scheduler>> selectedSchedulers;
    int lastInstant;

    static string normalizeToken(string token) {
        for (int i = 0; i < (int)token.size(); i++) {
            token[i] = (char)toupper((unsigned char)token[i]);
        }
        return token;
    }

    static int extractQuantum(const string& token, int fallback) {
        size_t dash = token.find('-');
        if (dash == string::npos || dash + 1 >= token.size())
            return fallback;

        int q = 0;
        for (size_t i = dash + 1; i < token.size(); i++) {
            if (!isdigit((unsigned char)token[i]))
                return fallback;
            q = q * 10 + (token[i] - '0');
        }
        return q > 0 ? q : fallback;
    }

public:
    Simulator() : lastInstant(0) {}

    void clearAlgorithms() {
        selectedSchedulers.clear();
    }

    void setLastInstant(int value) {
        lastInstant = value;
    }

    int getLastInstant() const {
        return lastInstant;
    }

    int recommendedLastInstant() const {
        int maxArrival = 0;
        int totalService = 0;
        for (int i = 0; i < (int)baseProcesses.size(); i++) {
            maxArrival = max(maxArrival, baseProcesses[i].arrivalTime);
            totalService += baseProcesses[i].serviceTime;
        }
        // Safe upper bound for completion time across all schedulers:
        // all service time plus the latest arrival moment.
        return maxArrival + totalService;
    }

    void loadProcesses(const vector<Process>& processes) {
        baseProcesses = processes;
        sort(baseProcesses.begin(), baseProcesses.end(),
            [](const Process& a, const Process& b) {
                if (a.arrivalTime != b.arrivalTime)
                    return a.arrivalTime < b.arrivalTime;
                return a.name < b.name;
            });
    }

    // Expected line format:
    // name arrival service [priority]
    // Example:
    // A 0 4
    // B 1 3
    bool loadProcessesFromText(const string& text) {
        vector<Process> parsed;
        istringstream input(text);
        string line;

        while (getline(input, line)) {
            if (line.empty())
                continue;

            istringstream row(line);
            string name;
            int arrival = 0;
            int service = 0;
            int priority = 0;

            if (!(row >> name >> arrival >> service))
                return false;

            if (row >> priority)
                parsed.push_back(Process(name, arrival, service, priority));
            else
                parsed.push_back(Process(name, arrival, service));
        }

        loadProcesses(parsed);
        return true;
    }

    // Supported tokens:
    // FCFS, SPN, SRT, HRRN, FB-1, FB-2I, RR-<q>, AGING-<q>
    bool addAlgorithm(const string& rawToken) {
        string token = normalizeToken(rawToken);

        if (token == "FCFS") {
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new FCFS()));
            return true;
        }
        if (token == "SPN") {
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new SPN()));
            return true;
        }
        if (token == "SRT") {
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new SRT()));
            return true;
        }
        if (token == "HRRN") {
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new HRRN()));
            return true;
        }
        if (token == "FB-1") {
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new FeedbackQ1()));
            return true;
        }
        if (token == "FB-2I") {
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new FeedbackQ2i()));
            return true;
        }
        if (token.find("RR") == 0) {
            int q = extractQuantum(token, 1);
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new RoundRobin(q)));
            return true;
        }
        if (token.find("AGING") == 0) {
            int q = extractQuantum(token, 1);
            selectedSchedulers.push_back(unique_ptr<Scheduler>(new Aging(q)));
            return true;
        }

        return false;
    }

    bool addAlgorithmsFromCsv(const string& csv) {
        istringstream ss(csv);
        string token;
        bool allOk = true;

        while (getline(ss, token, ',')) {
            // Trim outer spaces
            while (!token.empty() && isspace((unsigned char)token.front()))
                token.erase(token.begin());
            while (!token.empty() && isspace((unsigned char)token.back()))
                token.pop_back();

            if (token.empty())
                continue;

            if (!addAlgorithm(token))
                allOk = false;
        }

        return allOk;
    }

    vector<SimulationResult> runAll() {
        vector<SimulationResult> results;
        if (baseProcesses.empty() || selectedSchedulers.empty())
            return results;

        int horizon = lastInstant > 0 ? lastInstant : recommendedLastInstant();

        for (int i = 0; i < (int)selectedSchedulers.size(); i++) {
            vector<Process> working = baseProcesses;
            for (int p = 0; p < (int)working.size(); p++)
                working[p].reset();

            selectedSchedulers[i]->run(working, horizon);

            SimulationResult out;
            out.algorithmName = selectedSchedulers[i]->name;
            out.quantum = selectedSchedulers[i]->quantum;
            out.processes = working;
            out.timeline = selectedSchedulers[i]->timeline;
            results.push_back(out);
        }

        return results;
    }
};
