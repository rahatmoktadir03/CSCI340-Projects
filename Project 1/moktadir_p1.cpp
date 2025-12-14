// CSCI 340 - Programming Project 1
// Rahat Moktadir
// 24188226

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <pthread.h>
#include <random>
#include <sstream>

struct Task {
    std::string name;
    int priority;
    int burst;
    int arrival_time;
    // From start_time to remaining_burst, used for additional calculations for metrics
    int start_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int remaining_burst;
};

std::vector<Task> tasks;

// --- All the Helper Functions ---

// This will print out the Gnatt chart and the performance metrics for a given schedule
void print_results(const std::string& algo_name, const std::vector<Task>& completed_tasks, const std::stringstream& gantt_stream, const std::vector<Task>& original_tasks = {}) {
    std::cout << algo_name << ":" << std::endl;

    // For the PS, this function would print arrival times first
    if (algo_name == "PS") {
        std::cout << "Arrival Times";
        for (const auto& task : original_tasks) {
            std::cout << task.name << "=" << task.arrival_time << " ";
        }
        std::cout << std::endl;
    }
    std::cout << gantt_stream.str() << std::endl;

    //This function would calculate the average waiting time and turnaround times
    double total_waiting_time = 0;
    double total_turnaround_time = 0;
    for (const auto& task : completed_tasks) {
        total_waiting_time += task.waiting_time;
        total_turnaround_time += task.turnaround_time;
    }
    double avg_waiting_time = total_waiting_time / completed_tasks.size();
    double avg_turnaround_time = total_turnaround_time / completed_tasks.size();

    //This would set the precision for the output
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average Waiting Time: " << avg_waiting_time << std::endl;
    std::cout << "Average Turnaround Time: " << avg_turnaround_time << std::endl;
    std::cout << std::endl;
}

// --- All the Scheduling Implementations ---

// First Come First Serve Scheduling (FCFS)
void* fcfs_scheduler(void* arg) {
    std::vector<Task> fcfs_tasks = tasks;
    int current_time = 0;
    std::stringstream gantt;

    //This would process each task in the order they arrive
    for (auto& task : fcfs_tasks) {
        task.start_time = current_time;
        task.completion_time = current_time + task.burst;

        //Set the arrival time to 0 for FCFS
        task.turnaround_time = task.completion_time - 0;
        task.waiting_time = task.turnaround_time - task.burst;
        gantt << task.name << " [" << task.start_time << "-" << task.completion_time << "], ";
        current_time = task.completion_time;
    }

    print_results("FCFS", fcfs_tasks, gantt);
    return NULL;
}

// Shortest Job First Scheduling (SJF)
void* sjf_scheduler(void* arg) {
    std::vector<Task> sjf_tasks = tasks;

    //This would sort tasks based on their burst times (low burst comes first)
    std::sort(sjf_tasks.begin(), sjf_tasks.end(), [](const Task& a, const Task& b) {
        if (a.burst != b.burst) {
            return a.burst < b.burst;
        }
        // Ties are broken at random
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib (0, 1);
        return distrib(gen) == 0;
    });

    int current_time = 0;
    std::stringstream gantt;

    // Tasks are processed on the basis of sorted order
    for (auto& task : sjf_tasks) {
        task.start_time = current_time;
        task.completion_time = current_time + task.burst;

        //Set the arrival time to 0 for SJF
        task.turnaround_time = task.completion_time - 0;
        task.waiting_time = task.turnaround_time - task.burst;
        gantt << task.name << " [" << task.start_time << "-" << task.completion_time << "], ";
        current_time = task.completion_time;
    }

    print_results("SJF", sjf_tasks, gantt);
    return NULL;
}

// Preemptive Priority Scheduling (PS)
void* ps_scheduler(void* arg) {
    std::vector<Task> ps_tasks = tasks;

    // Generating random arival times between 0 to 100
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib (0, 100);

    for (auto& task : ps_tasks) {
        task.arrival_time = distrib(gen);
        task.remaining_burst = task.burst;
    }

    std::vector<Task> completed_tasks;
    std::stringstream gantt;
    int current_time = 0;
    int completed_count = 0;
    std::string last_task_name = "";

    while (completed_count < ps_tasks.size()) {
        std::vector<int> ready_tasks_indices;
        // Finding all the tasks that have arrived and aren't completed yet
        for (int i = 0; i < ps_tasks.size(); ++i) {
            if (ps_tasks[i].arrival_time <= current_time && ps_tasks[i].remaining_burst > 0) {
                ready_tasks_indices.push_back(i);
            }
        }

        if (ready_tasks_indices.empty()) {
            current_time++;
            continue;
        }

        // Finding the task with the highest priority (lowest priority number)  
        int high_priority_index = ready_tasks_indices[0];
        for (size_t i = 1; i < ready_tasks_indices.size(); ++i) {
            int current_idx = ready_tasks_indices[i];
            if (ps_tasks[current_idx].priority < ps_tasks[high_priority_index].priority) {
                high_priority_index = current_idx;
            }
        }
        
        Task& current_task = ps_tasks[high_priority_index];

        //Gantt chart update (when new task is running)
        if (current_task.name != last_task_name) {
            if (!last_task_name.empty()) {
                gantt << "-"  << current_time << "], ";
            }
            gantt << current_task.name << " [" << current_time;
            last_task_name = current_task.name;
        }

        // Process the current task for 1 time unit
        current_task.remaining_burst--;
        current_time++;

        // Checking if the task is completed
        if (current_task.remaining_burst == 0) {
            current_task.completion_time = current_time;
            current_task.turnaround_time = current_task.completion_time - current_task.arrival_time;
            current_task.waiting_time = current_task.turnaround_time - current_task.burst;
            completed_tasks.push_back(current_task);
            completed_count++;

            // Finshing the Gantt chart entry for the completed task
            if (completed_count ==  ps_tasks.size()) {
                gantt << "-"  << current_time << "], ";
            }
        }
    }

    print_results("PS", completed_tasks, gantt, ps_tasks);
    return NULL;
}

// --- The Main Function ---
int main() {
    // Read tasks from the input file
    std::ifstream infile("input.txt");
    std::string name;
    int priority, burst;
    while (infile >> name >> priority >> burst) {
        tasks.push_back({name, priority, burst, 0, 0, 0, 0, 0, burst});
    }
    infile.close();

    pthread_t threads[3];
    // Creating threads for each scheduling algorithm
    pthread_create(&threads[0], NULL, fcfs_scheduler, NULL);
    pthread_join(threads[0], NULL);

    pthread_create(&threads[1], NULL, sjf_scheduler, NULL);
    pthread_join(threads[1], NULL);

    pthread_create(&threads[2], NULL, ps_scheduler, NULL);
    pthread_join(threads[2], NULL);

    return 0; // End of main, prints out all the threads
}

