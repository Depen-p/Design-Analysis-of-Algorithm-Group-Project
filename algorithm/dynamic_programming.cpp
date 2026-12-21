#include <iostream>
#include <iomanip>   // for setw()
#include <vector>
#include <algorithm> // for max()
#include <chrono>    // for the execution time
#include "../header.h"

void dynamic_programming(const vector<Task> &tasks, int time_limit) {
auto start = chrono::high_resolution_clock::now(); // start timer

    // Step 1: find the mandatory task and reserve its study time
    int mandatory_index = -1; // -1 = not found yet
    for (int i = 0; i < (int)tasks.size(); i++)
        if (tasks[i].mandatory) mandatory_index = i; // mark the index of the mandatory task

    if (mandatory_index == -1 || tasks[mandatory_index].study_time > time_limit) {
        cout << "\nDynamic Programming: no valid plan (no mandatory task, or it exceeds the time limit)\n";
        return;
    }

    // reserving hours for the mandatory task
    int available_hours = time_limit - tasks[mandatory_index].study_time;

    // Step 2: copy every task except the mandatory into 1-based arrays
    // index 0 is a dummy, so row 0 of the table = "no tasks yet"
    // For table row r:
    //   optional_importance[r] = how important that task is
    //   optional_hours[r]      = how many hours it needs
    //   original_index[r]      = where it sits in "tasks". Skipping the mandatory task shifts
    //                            the numbering, so this gets us back to the real task (and its ID)
    vector<int> optional_importance = {0}, optional_hours = {0}, original_index = {-1};
    for (int i = 0; i < (int)tasks.size(); i++) {
        if (i == mandatory_index) continue; // skip the mandatory task
        optional_importance.push_back(tasks[i].importance); // push_back adds to the end of the vector
        optional_hours.push_back(tasks[i].study_time);
        original_index.push_back(i);
    }
    // optional_count = the last row of the table, so the loops know where to stop
    int optional_count = optional_importance.size() - 1; // -1 because of the dummy at index 0

    // Step 3: fill the DP table
    // It is a 2D grid because the best plan depends on two things:
    // which tasks we may use (row) and how many hours we have (column).
    // Row 0 and column 0 are already 0 (no tasks or no hours), so both loops start at 1.
    vector<vector<int>> dp_table(optional_count + 1, vector<int>(available_hours + 1, 0));
    for (int current_optional_task = 1; current_optional_task <= optional_count; current_optional_task++) {
        for (int hours = 1; hours <= available_hours; hours++) {
            if (optional_hours[current_optional_task] <= hours) // // the hours available >= hours needed, then take it and compute which decision is better using max method
                dp_table[current_optional_task][hours] = max(
                    optional_importance[current_optional_task] + dp_table[current_optional_task - 1][hours - optional_hours[current_optional_task]], // take it
                    dp_table[current_optional_task - 1][hours]); // skip it
            else // the hours available doesn't fit the hours needed
                dp_table[current_optional_task][hours] = dp_table[current_optional_task - 1][hours];
        }
    }

    // Step 4: trace back from the bottom-right cell to find which tasks were taken
    // The mandatory task goes in first. No sorting needed.
    vector<int> selected_tasks = {mandatory_index};
    int current_optional_task = optional_count; // last row
    int hours_left = available_hours;           // last column
    while (current_optional_task > 0 && hours_left > 0) {
        // value differs from the row above => the current task was taken
        if (dp_table[current_optional_task][hours_left] != dp_table[current_optional_task - 1][hours_left]) {
            selected_tasks.push_back(original_index[current_optional_task]);
            hours_left -= optional_hours[current_optional_task];
        }
        current_optional_task--;
    }

    auto end = chrono::high_resolution_clock::now(); // end timer here, so printing is not counted
    double execution_time = chrono::duration<double, micro>(end - start).count();

    // Step 5: print the DP table (one row per optional task, one column per hour)
    cout << "\nDP table (mandatory task " << tasks[mandatory_index].id << " reserved "
         << tasks[mandatory_index].study_time << "h, " << available_hours << "h left)\n";
    cout << setw(8) << "hours ->"; // setw(8) pads the next value to 8 characters, so the columns line up
    for (int hours = 0; hours <= available_hours; hours++) cout << setw(4) << hours;
    cout << "\n"; // new line only after the whole row is printed
    for (int row = 0; row <= optional_count; row++) {
        string row_label = "-"; // row 0 = no tasks yet
        // to_string turns the number into text, so it can be joined into a label like "T1(3h)"
        if (row > 0) row_label = tasks[original_index[row]].id + "(" + to_string(optional_hours[row]) + "h)";
        cout << setw(8) << row_label;
        for (int hours = 0; hours <= available_hours; hours++) cout << setw(4) << dp_table[row][hours];
        cout << "\n";
    }

    // Step 6: print the result (same layout as the other algorithms)
    int total_time = 0, total_importance = 0;
    vector<string> selected_ids; // for the comparison table
    cout << "\n=== Dynamic Programming ===\n";
    cout << "Selected tasks: ";
    for (int index : selected_tasks) { // index = position of a selected task in "tasks"
        const Task &t = tasks[index];
        if (!selected_ids.empty()) cout << ", ";
        cout << t.id << (t.mandatory ? " (mandatory)" : "");
        total_time += t.study_time;
        total_importance += t.importance;
        selected_ids.push_back(t.id);
    }
    cout << "\nTotal study time: " << total_time << "h (limit " << time_limit << "h)\n";
    cout << "Total importance: " << total_importance << "\n";
    cout << "Table cells computed: " << optional_count * available_hours << "\n";
    cout << "Execution time: " << execution_time << " microseconds\n";

    // record_result("Dynamic Programming", selected_ids, execution_time); // in compare.cpp
}