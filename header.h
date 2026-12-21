#pragma once
#include <string>
#include <vector>
using namespace std;

struct Task {
    string id;
    string course_name;
    int study_time; //Hours
    int importance; //Range from 1-10
    int deadline; //Days
    int difficulty; //Range from 1-5
    string type; //Task type, like revision or tutorial
    bool mandatory;
};

vector<Task> generate_task(int n, int time_limit, unsigned int set_seed);
void quicksort(const vector<Task> &tasks);
void greedy(const vector<Task> &tasks, int time_limit);
void dynamic_programming(const vector<Task> &tasks, int time_limit);
void backtracking(const vector<Task> &tasks, int time_limit);
void branch_and_bound(const vector<Task> &tasks, int time_limit);