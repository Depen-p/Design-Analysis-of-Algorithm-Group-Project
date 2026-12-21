#include <iostream>
#include <chrono>
#include <algorithm>
#include "../header.h"

static vector<Task> items; //Non-mandatory tasks, sorted by ratio (best first)
static vector<bool> chosen, best_chosen;
static int capacity, best_importance;
static long long explored, pruned;

// Fractional knapsack bound (for bounding only, the real plan stays whole tasks)
static double bound(int level, int used, int importance) {
    double b = importance;
    int left = capacity - used;
    for (int i = level; i < (int)items.size(); i++) {
        if (items[i].study_time <= left) {
            left -= items[i].study_time;
            b += items[i].importance;
        } else {
            b += (double)items[i].importance * left / items[i].study_time;
            break;
        }
    }
    return b;
}

static void search(int level, int used, int importance) {
    explored++;
    if (importance > best_importance) {
        best_importance = importance;
        best_chosen = chosen;
    }
    if (level == (int)items.size()) return;

    // Prune: this branch cannot beat the best plan found so far
    if (bound(level, used, importance) <= best_importance) {
        pruned++;
        return;
    }

    // Include items[level] (only if it fits), then exclude it
    if (used + items[level].study_time <= capacity) {
        chosen[level] = true;
        search(level + 1, used + items[level].study_time, importance + items[level].importance);
        chosen[level] = false;
    }
    search(level + 1, used, importance);
}

void branch_and_bound(const vector<Task> &tasks, int time_limit) {
    auto start = chrono::high_resolution_clock::now(); //Starts timer
    Task mandatory;
    items.clear();
    for (const Task &t : tasks) {
        if (t.mandatory) mandatory = t;
        else items.push_back(t);
    }

    capacity = time_limit - mandatory.study_time; //Mandatory task is forced in
    chosen.assign(items.size(), false);
    best_chosen = chosen;
    best_importance = mandatory.importance;
    explored = pruned = 0;

    sort(items.begin(), items.end(), [](const Task &a, const Task &b) {
        return a.importance * b.study_time > b.importance * a.study_time; //Highest ratio first
    });
    search(0, 0, mandatory.importance);
    auto end = chrono::high_resolution_clock::now(); //End timer here
    double time_us = chrono::duration<double, micro>(end - start).count();

    int total_time = mandatory.study_time;
    cout << "\n=== Branch and Bound ===\n";
    cout << "Selected tasks: " << mandatory.id << " (mandatory)";
    for (int i = 0; i < (int)items.size(); i++) {
        if (best_chosen[i]) {
            cout << ", " << items[i].id;
            total_time += items[i].study_time;
        }
    }
    cout << "\nTotal study time: " << total_time << "h (limit " << time_limit << "h)\n";
    cout << "Total importance: " << best_importance << "\n";
    cout << "Nodes explored: " << explored << "\n";
    cout << "Nodes pruned: " << pruned << "\n";
    cout << "Execution time: " << time_us << " microseconds\n";
}