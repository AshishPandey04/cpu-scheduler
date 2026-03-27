#include <iostream>
#include <string>
#include "Simulator.h"
#include "HTMLExporter.h"
using namespace std;

int main() {
    int n = 0, lastInstant = 0;
    cout << "Process count: ";
    cin >> n;
    cin.ignore();

    string processText, line;
    cout << "Enter each process: name arrival service [priority]\n";
    for (int i = 0; i < n; i++) {
        getline(cin, line);
        processText += line + "\n";
    }

    cout << "Algorithms CSV [FCFS,SPN,SRT,HRRN,FB-1,FB-2I,RR-q,AGING-q] (e.g. FCFS,RR-2,SPN): ";
    string algorithmsCsv;
    getline(cin, algorithmsCsv);
    cout << "Last instant (0 = auto): ";
    cin >> lastInstant;

    Simulator sim;
    if (!sim.loadProcessesFromText(processText) || !sim.addAlgorithmsFromCsv(algorithmsCsv)) return 1;
    sim.setLastInstant(lastInstant);
    vector<SimulationResult> results = sim.runAll();
    if (!HTMLExporter::exportToFile(results, "gantt_report.html", "CPU Scheduling Report")) return 1;

    cout << "Done. Open gantt_report.html\n";
    return 0;
}
