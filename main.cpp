#include "process_generator.h"
#include "scheduler.h"

#include <iostream>
#include <string>

static void print_usage(const char* prog) {
    std::cerr
        << "Usage:\n"
        << "  " << prog << " generate <input.txt> [output.txt]\n"
        << "  " << prog << " schedule <processes.txt> [rr_quantum=2] [mlq_threshold=5] [mlq_quantum=2]\n"
        << "  " << prog << " all      <input.txt>     [rr_quantum=2] [mlq_threshold=5] [mlq_quantum=2]\n"
        << "\nModes:\n"
        << "  generate  – produce process list from statistical parameters\n"
        << "  schedule  – run all scheduling algorithms on existing process file\n"
        << "  all       – generate then immediately schedule\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) { print_usage(argv[0]); return 1; }

    std::string mode       = argv[1];
    std::string file_arg   = argv[2];
    int rr_quantum         = (argc > 3) ? std::stoi(argv[3]) : 2;
    int mlq_threshold      = (argc > 4) ? std::stoi(argv[4]) : 5;
    int mlq_quantum        = (argc > 5) ? std::stoi(argv[5]) : 2;

    try {
        if (mode == "generate") {
            std::string out = (argc > 3) ? argv[3] : "output.txt";
            generate_processes(file_arg, out);
            std::cout << "Processes written to " << out << "\n";
            return 0;
        }

        // Load processes (generate first if "all" mode)
        std::vector<Process> procs;
        if (mode == "all") {
            procs = generate_processes(file_arg, "output.txt");
        } else if (mode == "schedule") {
            procs = load_processes(file_arg);
        } else {
            print_usage(argv[0]); return 1;
        }

        std::cout << "\n[Loaded " << procs.size() << " processes]\n";
        std::cout << "  RR quantum=" << rr_quantum
                  << "  MLQ threshold=" << mlq_threshold
                  << "  MLQ quantum=" << mlq_quantum << "\n";

        // Run all algorithms
        print_report(fcfs(procs));
        print_report(sjf_nonpreemptive(procs));
        print_report(priority_nonpreemptive(procs));
        print_report(round_robin(procs, rr_quantum));
        print_report(multilevel_queue(procs, mlq_threshold, mlq_quantum));

    } catch (const std::exception& ex) {
        std::cerr << "[ERROR] " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
