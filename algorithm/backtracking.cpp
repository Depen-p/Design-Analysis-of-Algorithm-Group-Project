#include <iostream>
#include <chrono>
#include "../header.h"

static vector<Task> items; //Non-mandatory tasks (original order, no sorting needed)
static vector<bool> chosen, best_chosen;
static int capacity, best_importance;
static long long visited, feasible;

static void search(int level, int used, int importance) {
    visited++;

    // Every task has been decided: this is one complete feasible plan
    if (level == (int)items.size()) {
        feasible++;
        if (importance > best_importance) {
            best_importance = importance;
            best_chosen = chosen;
        }
        return;
    }

    // Include items[level] (only if it fits), then exclude it
    if (used + items[level].study_time <= capacity) {
        chosen[level] = true;
        search(level + 1, used + items[level].study_time, importance + items[level].importance);
        chosen[level] = false; //Backtrack: undo the choice
    }
    search(level + 1, used, importance);
}

void backtracking(const vector<Task> &tasks, int time_limit) {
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
    visited = feasible = 0;

    search(0, 0, mandatory.importance);
    auto end = chrono::high_resolution_clock::now(); //End timer here
    double time_us = chrono::duration<double, micro>(end - start).count();

    int total_time = mandatory.study_time;
    cout << "\n=== Backtracking ===\n";
    cout << "Selected Task | Study Time | Importance Score | Mandatory\n";
    cout << mandatory.id << " " << mandatory.course_name << " | "
         << mandatory.study_time << "h | " << mandatory.importance << " | Yes\n";
    for (int i = 0; i < (int)items.size(); i++) {
        if (!best_chosen[i]) continue;
        cout << items[i].id << " " << items[i].course_name << " | "
             << items[i].study_time << "h | " << items[i].importance << " | No\n";
        total_time += items[i].study_time;
    }
    cout << "TOTAL | " << total_time << "h | " << best_importance << "\n";
    cout << "Time limit: " << time_limit << "h\n";
    cout << "Feasible solutions examined: " << feasible << "\n";
    cout << "Nodes visited: " << visited << "\n";
    cout << "Execution time: " << time_us << " microseconds\n";
}