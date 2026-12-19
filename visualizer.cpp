#include "scheduler.h"

#include <iomanip>
#include <iostream>
#include <string>

// Build a horizontal bar of `n` dashes (ASCII-safe)
static std::string hbar(int n) { return std::string(std::max(1,n), '-'); }

static std::string pid_label(int pid, int width) {
    std::string lbl = (pid == -1) ? "IDLE" : "P" + std::to_string(pid);
    if (static_cast<int>(lbl.size()) >= width) return lbl.substr(0, width);
    int pad = width - static_cast<int>(lbl.size());
    int lp  = pad / 2, rp = pad - lp;
    return std::string(lp, ' ') + lbl + std::string(rp, ' ');
}

// ── ASCII Gantt Chart ──────────────────────────────────────────────────────
//
//  +------+--+--------+----+
//  |  P1  |##|   P3   | P2 |
//  +------+--+--------+----+
//  0      6  8       16   20
//
void print_gantt(const ScheduleResult& result) {
    const int MAX_WIDTH = 120;

    auto& gantt = result.gantt;
    if (gantt.empty()) return;

    int total_time = gantt.back().end;
    double cpu = std::max(1.0, static_cast<double>(MAX_WIDTH) / total_time);

    std::string top, lbl, bot, ruler;
    top += "+";
    bot += "+";

    for (size_t i = 0; i < gantt.size(); ++i) {
        int seg = std::max(2, static_cast<int>((gantt[i].end - gantt[i].start) * cpu));
        top += hbar(seg) + "+";
        bot += hbar(seg) + "+";
        bool idle = (gantt[i].pid == -1);
        std::string fill = idle
            ? std::string(seg, ':')
            : pid_label(gantt[i].pid, seg);
        lbl += "|" + fill;
    }
    lbl += "|";

    // Time ruler
    for (size_t i = 0; i < gantt.size(); ++i) {
        int seg = std::max(2, static_cast<int>((gantt[i].end - gantt[i].start) * cpu));
        std::string t = std::to_string(gantt[i].start);
        ruler += t;
        int advance = seg + 1 - static_cast<int>(t.size());
        ruler += std::string(std::max(0, advance), ' ');
    }
    ruler += std::to_string(gantt.back().end);

    std::cout << "\n  Gantt Chart -- " << result.algo_name << "\n\n"
              << "  " << top << "\n"
              << "  " << lbl << "\n"
              << "  " << bot << "\n"
              << "  " << ruler << "\n\n";
}

// ── Per-process table ──────────────────────────────────────────────────────
void print_stats(const ScheduleResult& r) {
    std::cout << std::left
              << std::setw(6)  << "PID"
              << std::setw(10) << "Arrival"
              << std::setw(8)  << "Burst"
              << std::setw(10) << "Priority"
              << std::setw(8)  << "Start"
              << std::setw(8)  << "Finish"
              << std::setw(10) << "Wait"
              << std::setw(12) << "Turnaround"
              << "\n"
              << std::string(72, '-') << "\n";

    for (const auto& p : r.processes) {
        std::cout << std::left
                  << std::setw(6)  << p.id
                  << std::setw(10) << p.arrival_time
                  << std::setw(8)  << p.burst_time
                  << std::setw(10) << p.priority
                  << std::setw(8)  << p.start_time
                  << std::setw(8)  << p.finish_time
                  << std::setw(10) << p.waiting_time
                  << std::setw(12) << p.turnaround_time
                  << "\n";
    }
    std::cout << std::string(72, '-') << "\n";
}

// ── Full report ────────────────────────────────────────────────────────────
void print_report(const ScheduleResult& r) {
    std::cout << "\n================================================================\n"
              << "  Algorithm : " << r.algo_name << "\n"
              << "================================================================\n";

    print_gantt(r);
    print_stats(r);

    std::cout << std::fixed << std::setprecision(2)
              << "\n  >> Average Waiting Time    : " << r.avg_waiting_time    << " units\n"
              << "  >> Average Turnaround Time : " << r.avg_turnaround_time  << " units\n"
              << "\n";
}
