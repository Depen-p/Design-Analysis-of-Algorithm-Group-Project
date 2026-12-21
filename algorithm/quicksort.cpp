#include <iostream>
#include <iomanip>
#include "../header.h"

//Importance per hour, the higher the better
double ratio(Task t){
    return (double)t.importance / t.study_time;}
//Returns true if a should be placed before b
bool comes_before(Task a, Task b){
    if(ratio(a) != ratio(b))
    return ratio(a) > ratio(b);
    return a.importance > b.importance;} //If the ratio is the same, the one with higher importance comes first
int partition(vector<Task> &arr, int low, int high){
    swap(arr[(low + high) / 2], arr[high]); //Middle task as pivot
    Task pivot = arr[high];
    int i = low - 1;
    for(int j = low; j < high; j++){
        if(comes_before(arr[j], pivot)){
            i++;
            swap(arr[i], arr[j]);}}
    swap(arr[i + 1], arr[high]);
    return i + 1;}
void quick_sort(vector<Task> &arr, int low, int high){
    if(low >= high) return;
    int pivot = partition(arr, low, high);
    quick_sort(arr, low, pivot - 1);
    quick_sort(arr, pivot + 1, high);}
void quicksort(const vector<Task> &tasks){
    vector<Task> ranked = tasks; //Copy so the original dataset stays the same
    quick_sort(ranked, 0, ranked.size() - 1);
    cout << "\nQuicksort Ranking (Importance/Time Ratio)\n";
    for(int i = 0; i < ranked.size(); i++){
        Task t = ranked[i];
        cout << i + 1 << ". " << t.id << " | " << t.course_name << " | "
             << t.study_time << "h | " << t.importance
             << " | " << t.deadline << " days"
             << " | Ratio " << fixed << setprecision(2) << ratio(t)
             << (t.mandatory ? " | MANDATORY" : "") << "\n";}
}