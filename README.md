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

1. Run the program — a menu appears with all 8 modules.
2. Select any module (1-8) to see its individual demo.
3. Select option 9 to run the complete demo of all modules.
4. Select option 10 to exit.

Each module demonstrates:
- Why that specific data structure was chosen
- Insertion/addition of sample data
- Core operations (search, process, rank, route, etc.)
- Formatted output with visual indicators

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
