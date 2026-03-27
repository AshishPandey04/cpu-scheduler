#pragma once

#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "Simulator.h"

using namespace std;

class HTMLExporter {
private:
    static string escapeHtml(const string& value) {
        string out;
        for (int i = 0; i < (int)value.size(); i++) {
            char c = value[i];
            if (c == '&') out += "&amp;";
            else if (c == '<') out += "&lt;";
            else if (c == '>') out += "&gt;";
            else if (c == '"') out += "&quot;";
            else if (c == '\'') out += "&#39;";
            else out += c;
        }
        return out;
    }

    static string fmt2(float value) {
        ostringstream ss;
        ss << fixed << setprecision(2) << value;
        return ss.str();
    }

    static string renderTimeline(const SimulationResult& r) {
        ostringstream html;
        int lastInstant = (int)r.timeline.size();
        int n = (int)r.processes.size();

        html << "<div class='gantt-wrap'>\n";
        html << "<table class='gantt'>\n";

        // Time header
        html << "<thead><tr><th class='sticky'>Process</th>";
        for (int t = 0; t < lastInstant; t++) {
            html << "<th class='time'>" << t << "</th>";
        }
        html << "</tr></thead>\n";

        // Process rows
        html << "<tbody>\n";
        for (int i = 0; i < n; i++) {
            html << "<tr><th class='sticky proc'>" << escapeHtml(r.processes[i].name) << "</th>";
            for (int t = 0; t < lastInstant; t++) {
                char cell = r.timeline[t][i];
                const char* cls = "idle";
                const char* text = "&nbsp;";

                if (cell == '*') {
                    cls = "run";
                    text = "&#9632;";
                } else if (cell == '.') {
                    cls = "wait";
                    text = "&#8226;";
                }

                html << "<td class='" << cls << "' title='t=" << t << "'>" << text << "</td>";
            }
            html << "</tr>\n";
        }
        html << "</tbody></table></div>\n";
        return html.str();
    }

    static string renderStats(const SimulationResult& r) {
        ostringstream html;

        html << "<table class='stats'>\n";
        html << "<thead><tr>"
             << "<th>Process</th><th>Arrival</th><th>Service</th>"
             << "<th>Finish</th><th>Turnaround</th><th>NormTurn</th>"
             << "</tr></thead><tbody>\n";

        float sumTurn = 0.0f;
        float sumNorm = 0.0f;

        for (int i = 0; i < (int)r.processes.size(); i++) {
            const Process& p = r.processes[i];
            sumTurn += (float)p.turnAroundTime;
            sumNorm += p.normTurn;

            html << "<tr>"
                 << "<td>" << escapeHtml(p.name) << "</td>"
                 << "<td>" << p.arrivalTime << "</td>"
                 << "<td>" << p.serviceTime << "</td>"
                 << "<td>" << p.finishTime << "</td>"
                 << "<td>" << p.turnAroundTime << "</td>"
                 << "<td>" << fmt2(p.normTurn) << "</td>"
                 << "</tr>\n";
        }

        float avgTurn = r.processes.empty() ? 0.0f : sumTurn / (float)r.processes.size();
        float avgNorm = r.processes.empty() ? 0.0f : sumNorm / (float)r.processes.size();

        html << "<tr class='avg'>"
             << "<td colspan='4'>Average</td>"
             << "<td>" << fmt2(avgTurn) << "</td>"
             << "<td>" << fmt2(avgNorm) << "</td>"
             << "</tr>\n";

        html << "</tbody></table>\n";
        return html.str();
    }

public:
    static string buildReport(const vector<SimulationResult>& results, const string& title = "CPU Scheduling Report") {
        ostringstream html;

        html << "<!doctype html>\n<html><head>\n";
        html << "<meta charset='utf-8'>\n";
        html << "<meta name='viewport' content='width=device-width, initial-scale=1'>\n";
        html << "<title>" << escapeHtml(title) << "</title>\n";
        html << "<style>\n"
             << ":root{--bg:#0f172a;--panel:#111827;--panel2:#1f2937;--text:#e5e7eb;"
             << "--muted:#9ca3af;--run:#22c55e;--wait:#f59e0b;--idle:#334155;--accent:#38bdf8;}\n"
             << "*{box-sizing:border-box} body{margin:0;padding:24px;background:linear-gradient(180deg,#020617,#0f172a);"
             << "color:var(--text);font-family:Segoe UI,Arial,sans-serif;}\n"
             << "h1{margin:0 0 14px;font-size:28px} .hint{color:var(--muted);margin-bottom:18px}\n"
             << ".card{background:rgba(17,24,39,.92);border:1px solid #1e293b;border-radius:14px;padding:14px 14px 18px;"
             << "margin:0 0 20px;box-shadow:0 10px 25px rgba(0,0,0,.25)}\n"
             << ".alg-title{display:flex;align-items:center;justify-content:space-between;gap:12px;margin:0 0 10px}\n"
             << ".alg-title h2{margin:0;font-size:20px}\n"
             << ".badge{font-size:12px;padding:4px 8px;background:#082f49;color:#7dd3fc;border:1px solid #0c4a6e;border-radius:999px}\n"
             << ".legend{display:flex;gap:12px;flex-wrap:wrap;color:var(--muted);font-size:13px;margin:10px 0 14px}\n"
             << ".dot{display:inline-block;width:10px;height:10px;border-radius:2px;margin-right:6px;vertical-align:middle}\n"
             << ".d-run{background:var(--run)} .d-wait{background:var(--wait)} .d-idle{background:var(--idle)}\n"
             << ".gantt-wrap{overflow:auto;border:1px solid #1e293b;border-radius:10px}\n"
             << "table{border-collapse:collapse;width:max-content;min-width:100%}\n"
             << ".gantt th,.gantt td{border:1px solid #1f2937;text-align:center;font-size:12px;padding:6px 7px}\n"
             << ".gantt th{background:#0b1220;color:#cbd5e1;position:sticky;top:0;z-index:2}\n"
             << ".gantt .sticky{position:sticky;left:0;z-index:3;background:#0b1220;text-align:left;padding-left:10px}\n"
             << ".gantt .proc{min-width:92px}\n"
             << ".gantt .time{min-width:26px}\n"
             << ".gantt td.run{background:rgba(34,197,94,.25);color:#86efac}\n"
             << ".gantt td.wait{background:rgba(245,158,11,.22);color:#fcd34d}\n"
             << ".gantt td.idle{background:rgba(51,65,85,.35)}\n"
             << ".stats{margin-top:12px;width:100%;border:1px solid #1e293b;border-radius:10px;overflow:hidden}\n"
             << ".stats th,.stats td{border:1px solid #1f2937;padding:8px 10px;text-align:center;font-size:13px}\n"
             << ".stats th{background:#0b1220;color:#cbd5e1}\n"
             << ".stats tr:nth-child(even){background:rgba(30,41,59,.35)}\n"
             << ".stats .avg td{font-weight:700;background:rgba(56,189,248,.10)}\n"
             << "</style>\n</head><body>\n";

        html << "<h1>" << escapeHtml(title) << "</h1>\n";
        html << "<div class='hint'>Gantt visualization for all selected CPU scheduling algorithms.</div>\n";

        if (results.empty()) {
            html << "<div class='card'><strong>No results</strong><div class='hint'>Run the simulator first.</div></div>\n";
        } else {
            for (int i = 0; i < (int)results.size(); i++) {
                const SimulationResult& r = results[i];

                html << "<section class='card'>\n";
                html << "<div class='alg-title'>"
                     << "<h2>" << escapeHtml(r.algorithmName) << "</h2>";
                if (r.quantum > 0) {
                    html << "<span class='badge'>quantum = " << r.quantum << "</span>";
                }
                html << "</div>\n";

                html << "<div class='legend'>"
                     << "<span><span class='dot d-run'></span>Running</span>"
                     << "<span><span class='dot d-wait'></span>Waiting</span>"
                     << "<span><span class='dot d-idle'></span>Idle/Not Arrived</span>"
                     << "</div>\n";

                html << renderTimeline(r);
                html << renderStats(r);
                html << "</section>\n";
            }
        }

        html << "</body></html>\n";
        return html.str();
    }

    static bool exportToFile(const vector<SimulationResult>& results,
                             const string& outputPath = "gantt_report.html",
                             const string& title = "CPU Scheduling Report") {
        ofstream out(outputPath.c_str(), ios::out | ios::trunc);
        if (!out.is_open())
            return false;

        out << buildReport(results, title);
        out.close();
        return true;
    }
};
