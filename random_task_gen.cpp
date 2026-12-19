#include <iostream>
#include <vector>
#include <string>
#include <random>
#include "header.h"

mt19937 gen; //Seeded inside generate_task
int rnd(int lo, int hi) { //Function to make it easier to generate multiple numbers when generating the tasks
    uniform_int_distribution<int> dist(lo, hi);
    return dist(gen);
}

vector<Task> generate_task(int n, int time_limit, unsigned int set_seed) { //Input n for how much tasks to generate
    gen.seed(set_seed);
    string course_name[] = {"Computer Architecture", "Database", 
                            "Design and Analysis of Algorithm", 
                            "Probability Theory", 
                            "Python and Tensorflow Programming"}; //Current DSC courses
    string task_types[] = {"Tutorial", "Assignment", "Revision", "Practice"};

    vector<Task> tasks(n); //Dataset were going to use
    for (int i = 0; i < n; i++) { //Loop to randomly add into tasks(n)
        tasks[i].id = "T" + to_string(i + 1);
        tasks[i].course_name = course_name[rnd(0, 4)]; //Choose 1 out of the 5 courses
        tasks[i].study_time = rnd(1, 6); // All these uses the function rnd created above
        tasks[i].importance = rnd(1, 10);
        tasks[i].deadline = rnd(1, 14);
        tasks[i].difficulty = rnd(1, 5);
        tasks[i].type = task_types[rnd(0, 3)]; //Choose 1 out of the 4 types of courses
        tasks[i].mandatory  = false;
    }
    
    int m = rnd(0, n - 1); 
    tasks[m].mandatory = true; //Pick exactly one mandatory task
    if (tasks[m].study_time > time_limit)
        tasks[m].study_time = time_limit; //Mandatory task must be within time limit

    return tasks;
}