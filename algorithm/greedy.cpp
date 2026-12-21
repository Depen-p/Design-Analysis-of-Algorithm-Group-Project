#include <iostream>
#include <chrono>
#include "../header.h"

void quick_sort(vector<Task> &arr, int low, int high); //Defined in quicksort.cpp

//Greedy rule: take the mandatory task first, then the best importance/time ratio that still fits
vector<Task> greedy_select(const vector<Task> &tasks, int time_limit) {
    vector<Task> plan, rest;
    int time_left=time_limit;
    for (const Task &t : tasks){
        if (t.mandatory){
            plan.push_back(t);
            time_left -= t.study_time;
        }else{
            rest.push_back(t);}}
    quick_sort(rest, 0, rest.size() - 1); //Sort by ratio, reuses the quicksort module
    for (const Task &t : rest){
        if (t.study_time <= time_left){
            plan.push_back(t);
            time_left -= t.study_time;}}
    return plan;
}
void greedy(const vector<Task> &tasks, int time_limit){
    //One run is too fast to measure, so repeat it and take the average
    const int runs=1000;
    auto start=chrono::high_resolution_clock::now();
    for(int r=0; r < runs; r++) greedy_select(tasks, time_limit);
    auto end=chrono::high_resolution_clock::now();
    double avg_us=chrono::duration<double, micro>(end - start).count() / runs;

    vector<Task> plan=greedy_select(tasks, time_limit);
    int total_time=0, total_importance=0;
    cout << "\nGreedy Study Plan (T=" << time_limit << " hours)\n";
    for (int i=0; i < (int)plan.size(); i++) {
        const Task &t=plan[i];
        total_time += t.study_time;
        total_importance += t.importance;
        cout << i + 1 << ". " << t.id << " | " << t.course_name << " | "
             << t.study_time << "h | " << t.importance
             << " | " << t.deadline << " days"
             << (t.mandatory ? " | MANDATORY" : "") << "\n";
    }
    cout << "Total study time : " << total_time << " / " << time_limit << " hours\n";
    cout << "Total importance : " << total_importance << "\n";
    cout << "Average time     : " << avg_us << " ms\n";
}