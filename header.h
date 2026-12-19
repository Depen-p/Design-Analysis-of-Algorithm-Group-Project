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
void quicksort();
void greedy();
void dynamic_programming();
void backtracking();
void branch_and_bound();