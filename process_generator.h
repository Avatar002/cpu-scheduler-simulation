#pragma once
#include <string>
#include <vector>

struct Process {
    int id;
    int arrival_time;
    int burst_time;
    int priority;
    // Runtime fields (used by scheduler)
    int remaining_time = 0;
    int start_time     = -1;
    int finish_time    = 0;
    int waiting_time   = 0;
    int turnaround_time= 0;
};

std::vector<Process> generate_processes(const std::string& input_file,
                                        const std::string& output_file);
std::vector<Process> load_processes(const std::string& file);
