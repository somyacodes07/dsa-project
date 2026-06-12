# ExamGuard — Online Exam Proctoring Anomaly Flag System

An industry-style, modular C++ system that solves 8 real-world online exam proctoring problems using appropriate Data Structures and Algorithms.

## Problem Statement

ExamGuard is an online examination platform used by universities to conduct remote examinations. The platform addresses:

1. Slow banned-word detection
2. No sequential logging of student activity
3. Monitoring events arriving out of order
4. Slow student identity verification
5. No suspicion ranking system
6. No network visualization for proxy detection
7. Inefficient connection health checks
8. Slow manual grading assignment

## Module Overview

| # | Module | Data Structure | Algorithm | Time Complexity |
|---|--------|---------------|-----------|-----------------|
| 1 | Banned Word Detection | Trie | Insert/Search/Prefix | O(L) per word |
| 2 | Browser Activity Logger | Singly Linked List | Traversal | O(1) insert |
| 3 | Live Monitoring Stream | Queue (FIFO) | Enqueue/Dequeue | O(1) per op |
| 4 | Identity Verification | Hash Map (unordered_map) | Hashing | O(1) average |
| 5 | Suspicion Ranking | Max-Heap (priority_queue) | Heap Ops | O(log n) |
| 6 | Network Monitoring | Graph (Adjacency List) | BFS | O(V+E) |
| 7 | Connection Health | Weighted Graph | Dijkstra | O((V+E) log V) |
| 8 | Smart Grading | Min-Heap (priority_queue) | Heap Ops | O(log n) |

## Project Structure

```
ExamGuard/
├── include/
│   ├── TrieNode.h
│   ├── ActivityNode.h
│   └── GraphEdge.h
├── models/
│   ├── Student.h
│   ├── MonitorEvent.h
│   └── Grader.h
├── modules/
│   ├── BannedWordDetector.h / .cpp
│   ├── ActivityLogger.h / .cpp
│   ├── MonitoringStreamProcessor.h / .cpp
│   ├── IdentityVerifier.h / .cpp
│   ├── SuspicionRanker.h / .cpp
│   ├── NetworkMonitor.h / .cpp
│   ├── ConnectionHealth.h / .cpp
│   └── GradingDistributor.h / .cpp
├── utils/
│   ├── DisplayHelper.h
│   └── DisplayHelper.cpp
├── docs/
│   ├── Report.md
│   └── VivaQuestions.md
├── test/
│   └── SampleRun.md
├── main.cpp
├── Makefile
└── README.md
```

## Build Instructions

### Prerequisites

- C++ compiler with C++17 support (g++ or clang++)
- macOS or Linux terminal
- Make (included with Xcode Command Line Tools on macOS)

### Compile

```bash
cd ExamGuard
make all
```

### Run

```bash
./ExamGuard
```

Or compile and run in one step:

```bash
make run
```

### Clean Build

```bash
make rebuild
```

## How to Use

When you run the application, you are greeted with a Role Selection portal:

1. **Student Portal (Simulate Exam Taking)**
   - **Register** a new student or **Login** with a preloaded Student ID (e.g., `STU001` through `STU005` or registration `REG2024001`).
   - Write exam answers or copy-paste text (scanned by **Trie Banned Word Detector**).
   - Simulate focus loss / tab switches (registers a suspicion flag).
   - Simulate webcam/mic offline alerts (enqueues a hardware event to the proctor stream).
   - Run a network latency diagnostic to the database server (computes shortest paths via **Dijkstra**).
   - Submit the exam (automatically distributes paper workloads to the least busy grader using a **Min-Heap**).
   
2. **Admin / Proctor Dashboard (Live Control Panel)**
   - Log in using one of the pre-registered administrator accounts:
     - **Username**: `admin` | **Password**: `examguard2026`
     - **Username**: `proctor` | **Password**: `monitor123`
     - **Username**: `examcell` | **Password**: `exam@456`
   - Monitor students sorted by suspicion score in the **Max-Heap Suspicion Ranker**.
   - Pull and process hardware disconnect events from the FIFO alert queue.
   - Run graph traversal (BFS) to detect groups of students sharing proxies or IP addresses.
   - Adjust sub-module interactive parameters using the individual configurator menus.

3. **Run Automated Demo (All Modules Sequential)**
   - Automatically executes the sequential pre-loaded demo of all 8 modules.

4. **Exit**
   - Safely terminates the simulation session.

## Technologies Used

- **Language**: C++17
- **Build System**: Make
- **Data Structures**: Trie, Linked List, Queue, Hash Map, Max-Heap, Min-Heap, Graph
- **Algorithms**: Trie Search, BFS, Dijkstra's Shortest Path, Heap Operations
- **UI**: ANSI Color Codes, Box-Drawing Characters, Unicode Symbols

## Team

Built as a semester project for Data Structures and Algorithms.

## License

This project is for educational purposes.
