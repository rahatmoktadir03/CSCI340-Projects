# CSCI 340 Projects

Course projects for CSCI 340: Operating Systems, implemented in C++ and Python.

## Projects

### [Project 1: CPU Scheduling](./Project%201/moktadir_p1.cpp)

A C++ simulation comparing three CPU scheduling algorithms:

- **FCFS** - First Come, First Served
- **SJF** - Shortest Job First
- **PS** - Preemptive Priority Scheduling

The program reads task data from `input.txt`, prints a Gantt-style timeline for each algorithm, and calculates average waiting and turnaround times.

**Requirements:** A C++ compiler with pthread support.

**Run:**

```bash
cd "Project 1"
g++ -std=c++17 moktadir_p1.cpp -pthread -o scheduler
./scheduler
```

`input.txt` contains tasks in the format `name priority burst`. The executable currently reads this file relative to the directory from which it is run.

### [Project 2: Page Replacement Algorithms](./Project%202/Project2SourceCode.py)

A Python implementation comparing page replacement algorithms using three reference strings and three memory frames:

- **OPT** - Optimal replacement
- **LRU** - Least Recently Used

The program reports the page fault count for each algorithm and reference string.

**Requirements:** Python 3.

**Run:**

```bash
cd "Project 2"
python3 Project2SourceCode.py
```

## Repository Structure

```text
CSCI340-Projects/
├── Project 1/
│   ├── moktadir_p1.cpp
│   ├── input.txt
│   └── scheduler
└── Project 2/
    ├── Project2SourceCode.py
    └── readme.txt
```

## Author

Rahat Moktadir
