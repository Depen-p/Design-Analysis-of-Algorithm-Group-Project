#include <iostream>
#include <vector>
#include <string>
#include "header.h"
using namespace std;

int main() {
    int dataset_type;
    cout << "1. Low Pressure Dataset\n2. High Pressure Dataset\n3. Importance Focused Dataset\n";
    cout << "Or type any other positive number to use it as a custom seed\n\n";
    cout << "Input type : ";
    cin >> dataset_type;
    
    vector<Task> task;
    int time_limit; 
    switch (dataset_type) {
        case 1:
            time_limit = 40;
            task = generate_task(12, time_limit, 1); //Seed = 1 for low pressure dataset
            break;
        case 2:
            time_limit = 10;
            task = generate_task(12, time_limit, 12); //Seed = 12 for high pressure dataset
            break;
        case 3:
            time_limit = 20;
            task = generate_task(12, time_limit, 9); //Seed = 9 for importance focus dataset
            break;
        default:
            if (dataset_type < 1) return 0; 
            cout << "Custom seed " << dataset_type << "\n"; //This will happen if user puts random seed
            cout << "Input time limit (hours) : ";
            cin >> time_limit;
            if (time_limit < 1) {
                cout << "Time limit must be at least 1.\n";
                return 0;
            }
            task = generate_task(12, time_limit, dataset_type); //The seed will be inputted into generate_task, making a new dataset
    }
    
    cout << "\nTime limit : " << time_limit << "h\n";
    for (const Task &t : task) {
        cout << t.id << " | " << t.course_name << " | "
             << t.study_time << "h | " << t.importance
             << " | " << t.deadline << " days | " << t.difficulty
             << " | " << t.type
             << (t.mandatory ? " | MANDATORY" : "") << "\n";
    }

    int algorithm;
    cout << "\n1. Quick Sort\n2. Greedy\n3. Dynamic Programming\n4. Backtracking\n5. Branch and Bound\n\n";
    cout << "Input Algorithm : ";
    cin >> algorithm;

    switch (algorithm) {
        case 1: quicksort(task); break;
        case 2: greedy(task, time_limit); break;
        case 3: dynamic_programming(task, time_limit); break;
        case 4: backtracking(task, time_limit); break;
        case 5: branch_and_bound(task, time_limit); break;
        default: cout << "Invalid algorithm.\n";
    }
    return 0;
}