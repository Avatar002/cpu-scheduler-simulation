#pragma once
#include "process_generator.h"
#include <string>
#include <vector>

// A single time-slice entry in the Gantt chart
struct GanttEntry {
    int pid;   // -1 = CPU idle
    int start;
    int end;
};

struct ScheduleResult {
    std::vector<Process>    processes;
    std::vector<GanttEntry> gantt;
    double avg_waiting_time;
    double avg_turnaround_time;
    std::string algo_name;
};

// ── Scheduling algorithms ──────────────────────────────────────────────────
ScheduleResult fcfs(std::vector<Process> procs);
ScheduleResult sjf_nonpreemptive(std::vector<Process> procs);
ScheduleResult priority_nonpreemptive(std::vector<Process> procs);
ScheduleResult round_robin(std::vector<Process> procs, int quantum);

// Bonus: Multilevel Queue
// High-priority (priority >= threshold) uses FCFS; Low-priority uses RR
ScheduleResult multilevel_queue(std::vector<Process> procs,
                                int threshold = 5,
                                int quantum   = 2);

// ── Visualizer ─────────────────────────────────────────────────────────────
void print_gantt(const ScheduleResult& result);
void print_stats(const ScheduleResult& result);
void print_report(const ScheduleResult& result);
