#include <iostream>
#include <vector>
#include <string>
#include "header.h"
using namespace std;

int main() {
    int dataset_type;
    cout << "1. Low Pressure Dataset\n2. High Pressure Dataset\n3. Importance Focused Dataset\n\n";
    cout << "Input Dataset Type : ";
    cin >> dataset_type;
    
    vector<Task> task;
    switch (dataset_type) {
        case 1:
            task = generate_task(12, 40, 1); //Seed = 1 for low pressure dataset
            break;
        case 2:
            task = generate_task(12,10, 12); //Seed = 12 for high pressure dataset
            break;
        case 3:
            task = generate_task(12,20, 9); //Seed = 9 for importance focus dataset
            break;
        default:
            return 0;
    }
    
    
    for (const Task &t : task) {
        cout << t.id << " | " << t.course_name << " | "
             << t.study_time << "h | " << t.importance
             << " | " << t.deadline << " days | " << t.difficulty
             << " | " << t.type
             << (t.mandatory ? " | MANDATORY" : "") << "\n";
    }
    return 0;
}