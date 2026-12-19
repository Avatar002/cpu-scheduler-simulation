#include "process_generator.h"

#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

std::vector<Process> generate_processes(const std::string& input_file,
                                        const std::string& output_file) {
    std::ifstream fin(input_file);
    if (!fin) throw std::runtime_error("Cannot open input file: " + input_file);

    int n;
    double arr_mean, arr_std, burst_mean, burst_std;
    double priority_lambda;

    fin >> n
        >> arr_mean   >> arr_std
        >> burst_mean >> burst_std
        >> priority_lambda;

    std::mt19937 rng(std::random_device{}());
    std::normal_distribution<double> arr_dist(arr_mean, arr_std);
    std::normal_distribution<double> burst_dist(burst_mean, burst_std);
    std::poisson_distribution<int>   pri_dist(priority_lambda);

    std::vector<Process> procs;
    procs.reserve(n);

    for (int i = 1; i <= n; ++i) {
        Process p;
        p.id           = i;
        p.arrival_time = std::max(0, static_cast<int>(std::round(arr_dist(rng))));
        p.burst_time   = std::max(1, static_cast<int>(std::round(burst_dist(rng))));
        p.priority     = std::max(1, pri_dist(rng));
        p.remaining_time = p.burst_time;
        procs.push_back(p);
    }

    std::ofstream fout(output_file);
    if (!fout) throw std::runtime_error("Cannot write output file: " + output_file);

    fout << "Process_ID Arrival_Time Burst_Time Priority\n";
    for (const auto& p : procs)
        fout << p.id << " " << p.arrival_time << " "
             << p.burst_time << " " << p.priority << "\n";

    std::cout << "[ProcessGenerator] Generated " << n
              << " processes -> " << output_file << "\n";
    return procs;
}

std::vector<Process> load_processes(const std::string& file) {
    std::ifstream fin(file);
    if (!fin) throw std::runtime_error("Cannot open process file: " + file);

    std::string line;
    std::getline(fin, line); // skip header

    std::vector<Process> procs;
    int id, arr, burst, pri;
    while (fin >> id >> arr >> burst >> pri) {
        Process p;
        p.id = id; p.arrival_time = arr;
        p.burst_time = burst; p.priority = pri;
        p.remaining_time = burst;
        procs.push_back(p);
    }
    return procs;
}
