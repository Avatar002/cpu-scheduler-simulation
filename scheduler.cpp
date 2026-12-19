#include "scheduler.h"

#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <string>

// ── Helpers ────────────────────────────────────────────────────────────────

static void compute_stats(ScheduleResult& r) {
    double wt = 0, tat = 0;
    for (const auto& p : r.processes) { wt += p.waiting_time; tat += p.turnaround_time; }
    int n = static_cast<int>(r.processes.size());
    r.avg_waiting_time    = wt  / n;
    r.avg_turnaround_time = tat / n;
}

static void finalise(std::vector<Process>& procs) {
    for (auto& p : procs) {
        p.turnaround_time = p.finish_time - p.arrival_time;
        p.waiting_time    = p.turnaround_time - p.burst_time;
    }
}

// ── FCFS ──────────────────────────────────────────────────────────────────
ScheduleResult fcfs(std::vector<Process> procs) {
    std::sort(procs.begin(), procs.end(), [](const Process& a, const Process& b) {
        return a.arrival_time != b.arrival_time ? a.arrival_time < b.arrival_time : a.id < b.id;
    });

    ScheduleResult r; r.algo_name = "FCFS";
    int clock = 0;
    for (auto& p : procs) {
        if (clock < p.arrival_time) { r.gantt.push_back({-1, clock, p.arrival_time}); clock = p.arrival_time; }
        p.start_time  = clock;
        p.finish_time = clock + p.burst_time;
        r.gantt.push_back({p.id, clock, p.finish_time});
        clock = p.finish_time;
    }
    finalise(procs); r.processes = procs; compute_stats(r); return r;
}

// ── Non-preemptive SJF ────────────────────────────────────────────────────
ScheduleResult sjf_nonpreemptive(std::vector<Process> procs) {
    ScheduleResult r; r.algo_name = "SJF (Non-Preemptive)";
    int n = static_cast<int>(procs.size()), clock = 0, completed = 0;
    std::vector<bool> done(n, false);

    while (completed < n) {
        int best = -1;
        for (int i = 0; i < n; ++i) {
            if (done[i] || procs[i].arrival_time > clock) continue;
            if (best == -1
                || procs[i].burst_time < procs[best].burst_time
                || (procs[i].burst_time == procs[best].burst_time && procs[i].id < procs[best].id))
                best = i;
        }
        if (best == -1) {
            int next = INT_MAX;
            for (int i = 0; i < n; ++i) if (!done[i]) next = std::min(next, procs[i].arrival_time);
            r.gantt.push_back({-1, clock, next}); clock = next; continue;
        }
        auto& p = procs[best];
        p.start_time = clock; p.finish_time = clock + p.burst_time;
        r.gantt.push_back({p.id, clock, p.finish_time});
        clock = p.finish_time; done[best] = true; ++completed;
    }
    finalise(procs); r.processes = procs; compute_stats(r); return r;
}

// ── Non-preemptive Priority ───────────────────────────────────────────────
ScheduleResult priority_nonpreemptive(std::vector<Process> procs) {
    ScheduleResult r; r.algo_name = "Priority (Non-Preemptive, Highest = Best)";
    int n = static_cast<int>(procs.size()), clock = 0, completed = 0;
    std::vector<bool> done(n, false);

    while (completed < n) {
        int best = -1;
        for (int i = 0; i < n; ++i) {
            if (done[i] || procs[i].arrival_time > clock) continue;
            if (best == -1
                || procs[i].priority > procs[best].priority
                || (procs[i].priority == procs[best].priority && procs[i].id < procs[best].id))
                best = i;
        }
        if (best == -1) {
            int next = INT_MAX;
            for (int i = 0; i < n; ++i) if (!done[i]) next = std::min(next, procs[i].arrival_time);
            r.gantt.push_back({-1, clock, next}); clock = next; continue;
        }
        auto& p = procs[best];
        p.start_time = clock; p.finish_time = clock + p.burst_time;
        r.gantt.push_back({p.id, clock, p.finish_time});
        clock = p.finish_time; done[best] = true; ++completed;
    }
    finalise(procs); r.processes = procs; compute_stats(r); return r;
}

// ── Round Robin ───────────────────────────────────────────────────────────
ScheduleResult round_robin(std::vector<Process> procs, int quantum) {
    std::sort(procs.begin(), procs.end(), [](const Process& a, const Process& b) {
        return a.arrival_time != b.arrival_time ? a.arrival_time < b.arrival_time : a.id < b.id;
    });

    ScheduleResult r; r.algo_name = "Round Robin (quantum=" + std::to_string(quantum) + ")";
    int n = static_cast<int>(procs.size()), clock = 0, next_idx = 0, completed = 0;
    std::vector<int> rem(n);
    for (int i = 0; i < n; ++i) rem[i] = procs[i].burst_time;
    std::queue<int> rq;
    while (next_idx < n && procs[next_idx].arrival_time <= clock) rq.push(next_idx++);

    while (completed < n) {
        if (rq.empty()) {
            int t = procs[next_idx].arrival_time;
            r.gantt.push_back({-1, clock, t}); clock = t;
            while (next_idx < n && procs[next_idx].arrival_time <= clock) rq.push(next_idx++);
            continue;
        }
        int idx = rq.front(); rq.pop();
        auto& p = procs[idx];
        if (p.start_time == -1) p.start_time = clock;
        int run = std::min(quantum, rem[idx]);
        r.gantt.push_back({p.id, clock, clock + run});
        clock += run; rem[idx] -= run;

        std::vector<int> newly;
        while (next_idx < n && procs[next_idx].arrival_time <= clock) newly.push_back(next_idx++);
        std::sort(newly.begin(), newly.end(), [&](int a, int b){ return procs[a].id < procs[b].id; });
        for (int ni : newly) rq.push(ni);

        if (rem[idx] == 0) { p.finish_time = clock; ++completed; }
        else rq.push(idx);
    }
    finalise(procs); r.processes = procs; compute_stats(r); return r;
}

// ── : Multilevel Queue ───────────────────────────────────────────────
ScheduleResult multilevel_queue(std::vector<Process> procs, int threshold, int quantum) {
    std::vector<Process> high, low;
    for (const auto& p : procs) (p.priority >= threshold ? high : low).push_back(p);

    auto r_high = fcfs(high);
    auto r_low  = round_robin(low, quantum);

    ScheduleResult r;
    r.algo_name = "Multilevel Queue (Hi>=" + std::to_string(threshold)
                  + " FCFS | Lo RR q=" + std::to_string(quantum) + ")";

    for (auto g : r_high.gantt) r.gantt.push_back(g);
    int offset = r_high.gantt.empty() ? 0 : r_high.gantt.back().end;
    for (auto g : r_low.gantt) r.gantt.push_back({g.pid, g.start + offset, g.end + offset});

    // first occurrence = start_time, last occurrence = finish_time
    std::map<int,int> start_map, finish_map;
    for (const auto& g : r.gantt) {
        if (g.pid == -1) continue;
        finish_map[g.pid] = g.end;
        if (!start_map.count(g.pid)) start_map[g.pid] = g.start;
    }

    r.processes = procs;
    for (auto& p : r.processes) {
        p.start_time      = start_map.count(p.id)  ? start_map[p.id]  : -1;
        p.finish_time     = finish_map.count(p.id) ? finish_map[p.id] : 0;
        p.turnaround_time = p.finish_time - p.arrival_time;
        p.waiting_time    = p.turnaround_time - p.burst_time;
    }
    compute_stats(r); return r;
}
