# ExamGuard — Online Exam Proctoring Anomaly Flag System

An industry-style, modular C++ system designed to solve 8 real-world online exam proctoring problems using appropriate Data Structures and Algorithms. Developed for ITM Skills University as part of the DSA Coursework.

---

## Student Details
* **Student Name:** Somyajeet Singh
* **Roll Number / Student ID:** 150096725043
* **Program/Batch:** B.Tech Computer Science Engineering (CSE), Batch 2025-2029
* **Academic Term:** Semester II
* **Course Title:** Data Structures & Algorithms with C++
* **Institution:** ITM Skills University

---

## 1. Project Title
**ExamGuard: Online Exam Proctoring Anomaly Flag System**

---

## 2. Problem Statement
Remote online examinations have become a standard in modern education. However, conducting remote assessments at scale introduces major security, integrity, and administrative challenges:
1. **Slow Banned-Word Detection:** Manually scanning student answers or clipboard actions for millions of entries is impossible, and linear searches do not support real-time prefix-matching.
2. **Missing Sequential Audit Trails:** Browser history, tab focus loss, and window switches must be logged chronologically to construct an unalterable activity timeline.
3. **Out-of-Order Monitoring Streams:** Data packets representing hardware warnings (webcam feed, mic offline) arrive out of order due to network jitter and must be processed sequentially in arrival order.
4. **Slow Identity Verification:** Linear searches through university student databases cause massive latency delays during exam check-in.
5. **No Suspicion Ranking:** Proctors are overwhelmed by warnings and cannot prioritize who to review because there is no system to rank students by cumulative suspicion.
6. **Undetected Student Co-cheating Networks:** Students sharing proxy servers or collaborating locally cannot be easily identified without network graph cluster detection.
7. **Inefficient Routing to Servers:** There is no mechanism to determine the optimal connection path with minimal latency between student gateways and the central database.
8. **Workload Imbalance in Grading:** Manual paper assignment to instructors results in highly unbalanced grading workloads, causing delays.

---

## 3. Objectives
The core objectives of the ExamGuard system are:
- To design and implement a robust, high-performance C++ backend simulation that mimics real-world exam security.
- To maps exactly 8 distinct online test-taking anomalies or administrative constraints to 8 optimal Data Structures and Algorithms.
- To achieve real-time response times for critical tasks (e.g., $O(L)$ for word scans, $O(1)$ for identity verification).
- To balance grader assignment workloads dynamically and prevent grading bottlenecks.
- To detect proxy-sharing and collusion clusters using advanced graph algorithms.
- To provide an interactive, dual-portal console (Student Portal & Proctor Dashboard) for verification and administration.

---

## 4. System Overview / Architecture

### 4.1 High-Level Architecture
```
                         ┌────────────────────────────────────────────────────────┐
                         │                  ExamGuard Main Menu                   │
                         └───────┬──────────────┬──────────────┬───────────┬──────┘
                                 │              │              │           │
                                 ▼              ▼              ▼           ▼
                         ┌──────────────┐┌──────────────┐┌───────────┐┌───────────┐
                         │   Student    ││   Proctor    ││ Automated ││   Exit    │
                         │   Portal     ││  Dashboard   ││   Demo    ││           │
                         └───────┬──────┘└──────┬───────┘└───────────┘└───────────┘
                                 │              │
                                 ▼              ▼
                         ┌──────────────────────────────┐
                         │     Shared Utility Layer     │
                         │   (Display, Color, Console)  │
                         └──────────────────────────────┘
```

### 4.2 Data Flow Diagram
```
  [Student Actions]            [Monitoring Alerts]             [Admin Control]
         │                              │                             │
         ▼                              ▼                             ▼
┌─────────────────┐            ┌─────────────────┐           ┌─────────────────┐
│ Activity Logger │            │ Alert Stream    │           │ Identity        │
│ (Singly Linked  │            │ Processor       │           │ Verifier        │
│  List)          │            │ (FIFO Queue)    │           │ (Double Hash    │
└────────┬────────┘            └────────┬────────┘           │  Maps)          │
         │                              │                    └─────────────────┘
         ▼                              ▼
┌─────────────────┐            ┌─────────────────┐
│ Banned Word     │            │ Suspicion       │
│ Detector        ├───────────►│ Ranker          │
│ (Prefix Trie)   │            │ (Max-Heap)      │
└─────────────────┘            └────────┬────────┘
                                        │
                 ┌──────────────────────┴──────────────────────┐
                 ▼                                             ▼
┌─────────────────────────────────┐           ┌─────────────────────────────────┐
│ Network Monitor                 │           │ Connection Health               │
│ (Graph + BFS Connected Comp.)   │           │ (Weighted Graph + Dijkstra)     │
└─────────────────────────────────┘           └────────────────┬────────────────┘
                                                               │
                                                               ▼
                                              ┌─────────────────────────────────┐
                                              │ Smart Grading Distributor       │
                                              │ (Min-Heap Load Balancer)        │
                                              └─────────────────────────────────┘
```

---

## 5. Data Structures and Algorithms Used

| Module | Feature / Anomaly | Data Structure | Algorithm | Rationale |
|---|---|---|---|---|
| **1** | **Banned Word Detection** | Trie (Prefix Tree) | Insert, Search, Prefix | Matches typing character-by-character; supports prefix warnings ($O(L)$). |
| **2** | **Browser Activity Logger** | Singly Linked List | Tail-Append, Traversal | Captures chronological timeline events with constant append time ($O(1)$). |
| **3** | **Live Monitoring Stream** | Queue (`std::queue`) | FIFO Enqueue / Dequeue | Processes hardware anomalies in the order they arrive to maintain sequence ($O(1)$). |
| **4** | **Identity Verification** | Hash Map (`std::unordered_map`) | Hash Lookup | Instantly validates student login IDs and registrations ($O(1)$ average). |
| **5** | **Suspicion Ranking** | Max-Heap (`std::priority_queue`)| Heap Push / Pop / Rebuild | Keeps the most suspicious student at the top for real-time proctor audit ($O(\log n)$). |
| **6** | **Network Monitoring** | Graph (Adjacency List) | BFS Connected Components | Traces IP sharing networks and flags proxy collusion groups ($O(V+E)$). |
| **7** | **Connection Health** | Weighted Graph | Dijkstra's Shortest Path | Finds lowest-latency route between client nodes and database servers ($O((V+E)\log V)$). |
| **8** | **Smart Grading** | Min-Heap (`std::priority_queue` with `greater`) | Heap Push / Pop | Assigns completed exams to the instructor with the minimum workload ($O(\log n)$). |

---

## 6. Implementation Approach
ExamGuard is written using standard C++17 with a modular, directory-separated Object-Oriented structure:
- **`include/`**: Header declarations for nodes (`TrieNode.h`, `ActivityNode.h`, `GraphEdge.h`).
- **`models/`**: Domain structures containing entities (`Student.h`, `Grader.h`, `MonitorEvent.h`, `Admin.h`).
- **`modules/`**: The core business logic layer. Each module is encapsulated in its own class (e.g., `BannedWordDetector`, `SuspicionRanker`) implementing the respective data structure.
- **`utils/`**: Shared presentation helpers (`DisplayHelper.h` / `.cpp`) providing ANSI colors and box-drawing layout formats.
- **`main.cpp`**: Orchestrates the interactive menu loops, preloads seed database records, and hooks modules together.

---

## 7. Time and Space Complexity Analysis

### 7.1 Module Complexity Details

1. **Banned Word Trie:**
   - *Time Complexity:* Insertion and search are $O(L)$, where $L$ is the length of the word.
   - *Space Complexity:* $O(N \times L)$ worst-case for $N$ words of average length $L$.
2. **Activity Linked List:**
   - *Time Complexity:* $O(1)$ append with a tail pointer. $O(N)$ chronological traversal.
   - *Space Complexity:* $O(N)$ to store $N$ activities.
3. **FIFO Alert Queue:**
   - *Time Complexity:* $O(1)$ enqueue (push) and dequeue (pop).
   - *Space Complexity:* $O(N)$ for $N$ pending events.
4. **Identity Hash Map:**
   - *Time Complexity:* $O(1)$ average lookup, insertion, and deletion. $O(N)$ worst-case.
   - *Space Complexity:* $O(N)$ for $N$ student records.
5. **Suspicion Max-Heap:**
   - *Time Complexity:* $O(\log N)$ for insertion/pop, $O(1)$ to peek top. Rebuilding heap takes $O(N \log N)$.
   - *Space Complexity:* $O(N)$ elements.
6. **Network Graph (BFS):**
   - *Time Complexity:* $O(V + E)$ to traverse the adjacency list and find connected components, where $V$ is vertices (students/proxies) and $E$ is edges (connections).
   - *Space Complexity:* $O(V + E)$ to store the adjacency list.
7. **Connection Dijkstra:**
   - *Time Complexity:* $O((V + E) \log V)$ using a binary min-heap priority queue.
   - *Space Complexity:* $O(V + E)$ space.
8. **Grading Min-Heap:**
   - *Time Complexity:* $O(1)$ to fetch least busy grader, $O(\log N)$ to rebalance after workload increment.
   - *Space Complexity:* $O(N)$ for $N$ graders.

---

## 8. Execution Steps

### 8.1 Prerequisites
- A C++ compiler with C++17 support (`clang++` or `g++`).
- MacOS or Linux command line environment.
- `make` compiler tool.

### 8.2 Build and Compile
Clean and build the project binary:
```bash
make rebuild
```

### 8.3 Run
To launch the interactive proctoring console:
```bash
./ExamGuard
```
Or build and run in one step:
```bash
make run
```

---

## 9. Sample Inputs and Outputs

To run the predefined simulation walkthrough scenario:
1. Feed the simulation inputs:
   ```bash
   ./ExamGuard < test/sample_input.txt
   ```
2. The clean output will be saved inside `test/sample_output.txt`.

### 9.1 Demo Console Output snippet
```text
  ✓ Authentication Successful! Welcome, Aarav Sharma
  ℹ Your exam session is now ACTIVE and being monitored by ExamGuard.
...
  [QUESTION] Explain what a Stack is and its applications.
  Your Answer:  
  ✗ ALERT: Restricted language detected in your answer!
  ⚠   -> Flagged word: "cheat"
  ↑ Aarav Sharma: 15 → 35 (+20 for Banned word: cheat)
...
  #1 Aarav Sharma       │ STU001 │ Score: 70  │ [HIGH]
     ██████████████
  #2 Vikram Singh       │ STU005 │ Score: 45  │ [MEDIUM]
```

---

## 10. Screenshots

Below are screenshots demonstrating the UI and features of the C++ terminal execution:

### 10.1 Main Menu Interface
The landing screen allowing role selection and access to portals.
![Main Menu](docs/screenshots/welcome_menu.png)

### 10.2 Student Exam Portal & Live Warning Logs
Logs active student answer submissions, detects banned words, and updates suspicion scores.
![Student Session](docs/screenshots/student_session.png)

### 10.3 Proctor Command Center
Displays student suspicion ranking heap (Max-Heap) and grader allocation workloads (Min-Heap).
![Proctor Dashboard](docs/screenshots/proctor_dashboard.png)

### 10.4 Trie-based Banned Word Detection Demo
Demonstrates real-time insertion, prefix matching, and text scanning.
![Trie Demo](docs/screenshots/demo_trie.png)

### 10.5 Linked List Activity Timeline Replay
Shows chronological audit trails and step-by-step history replay.
![Linked List Demo](docs/screenshots/demo_linkedlist.png)

### 10.6 IP sharing & Proxy Collusion Graph BFS Analysis
BFS identifies connected components and isolates groups of cheating students.
![Graph BFS](docs/screenshots/demo_graph_bfs.png)

### 10.7 Connection Health Latency Check (Dijkstra)
Finds the lowest latency route from students' gateways to database nodes.
![Dijkstra Demo](docs/screenshots/demo_dijkstra.png)

### 10.8 Load-Balanced Grader Allocation (Min-Heap)
Workload allocation logs showing balanced distribution.
![Min-Heap Grader](docs/screenshots/demo_minheap.png)

---

## 11. Results and Observations
During execution, we observed that:
- **Trie Search:** Sub-millisecond string matching, allowing prefix detection while typing.
- **Max-Heap Suspicion Sorter:** Instantly exposes the highest-risk students at the top of the queue. If a student is active, their score adjusts and the proctor list shifts order dynamically.
- **Graph BFS Collusion Detector:** Identified clusters connecting `Student_A`, `Student_B`, and `Student_C` to a single proxy server. This enables preventative flags before exam completion.
- **Min-Heap Load Balancer:** Distributed 12 exams to 4 graders, resulting in an exact 3-exam workload per grader. No grader was overloaded.

---

## 12. Conclusion
ExamGuard successfully demonstrates the application of core DSA principles in a real-world software engineering scenario. Rather than using simplistic templates, the system leverages:
- **Tries** to prevent string-search bottlenecking.
- **Heaps** to handle live priority scheduling and workload balancing.
- **Graphs and BFS** to run network security forensics.
- **Linked Lists** to record chronological events.

The project meets all mandatory B.Tech Semester II guidelines for ITM Skills University.
