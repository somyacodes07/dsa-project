# ExamGuard — Project Report

## Online Exam Proctoring Anomaly Flag System

---

## 1. Introduction

ExamGuard is a comprehensive Online Exam Proctoring Anomaly Flag System built in C++. It addresses 8 critical challenges faced by online examination platforms during remote assessments. Each challenge is solved using an appropriate Data Structure or Algorithm, demonstrating practical application of DSA concepts in a real-world scenario.

---

## 2. Problem Statement

Universities conducting remote examinations face multiple operational challenges:

1. **Slow banned-word detection** — Manual scanning of student activity for forbidden terms is too slow for real-time monitoring.
2. **No sequential logging** — Student browser activities are not tracked in order, making it impossible to reconstruct timelines.
3. **Out-of-order events** — Monitoring events from webcams, keyboards, and audio arrive in random order and need ordered processing.
4. **Slow identity verification** — Verifying student identity during exam check-in is slow with linear search through student records.
5. **No suspicion ranking** — There is no system to rank students from most suspicious to least suspicious based on anomaly scores.
6. **No network visualization** — No way to detect groups of students sharing proxy servers or collaborating.
7. **Inefficient routing** — No mechanism to find the optimal (lowest-latency) route between exam servers.
8. **Unbalanced grading** — Manual assignment of completed exams to graders leads to workload imbalance.

---

## 3. System Architecture

### 3.1 High-Level Architecture

```
┌─────────────────────────────────────────────────────────────────────┐
│                        ExamGuard Main Menu                         │
├─────────┬──────────┬──────────┬──────────┬──────────┬──────────────┤
│ Module1 │ Module2  │ Module3  │ Module4  │ Module5  │  Module6-8   │
│ Trie    │ LinkedLst│ Queue    │ HashMap  │ MaxHeap  │ Graph/Heap   │
│ Banned  │ Activity │ Monitor  │ Identity │ Suspicion│ Net/Route/   │
│ Words   │ Logger   │ Stream   │ Verify   │ Ranking  │ Grading      │
└────┬────┴────┬─────┴────┬────┴────┬─────┴────┬─────┴──────┬───────┘
     │         │          │         │          │            │
     ▼         ▼          ▼         ▼          ▼            ▼
┌─────────────────────────────────────────────────────────────────────┐
│                     Shared Utility Layer                            │
│              (Display helpers, Menu system, Colors)                 │
└─────────────────────────────────────────────────────────────────────┘
```

### 3.2 Data Flow Diagram

```
  Student Activity          Monitoring Events         Admin Input
       │                         │                        │
       ▼                         ▼                        ▼
┌─────────────┐          ┌──────────────┐         ┌──────────────┐
│ Activity    │          │ Stream       │         │ Identity     │
│ Logger      │          │ Processor    │         │ Verifier     │
│ (LinkedList)│          │ (Queue)      │         │ (HashMap)    │
└──────┬──────┘          └──────┬───────┘         └──────────────┘
       │                        │
       ▼                        ▼
┌─────────────┐          ┌──────────────┐
│ Banned Word │          │ Suspicion    │
│ Detector    │◄─────────│ Ranker       │
│ (Trie)      │          │ (MaxHeap)    │
└─────────────┘          └──────┬───────┘
                                │
       ┌────────────────────────┤
       ▼                        ▼
┌─────────────┐          ┌──────────────┐
│ Network     │          │ Connection   │
│ Monitor     │          │ Health       │
│ (Graph+BFS) │          │ (Dijkstra)   │
└─────────────┘          └──────────────┘
                                │
                                ▼
                         ┌──────────────┐
                         │ Grading      │
                         │ Distributor  │
                         │ (MinHeap)    │
                         └──────────────┘
```

---

## 4. Feature-to-DSA Mapping

| # | Feature | Data Structure | Algorithm | Insert | Search/Process | Space |
|---|---------|---------------|-----------|--------|----------------|-------|
| 1 | Banned Word Detection | Trie | Insert/Search/Prefix | O(L) | O(L) | O(N×L) |
| 2 | Browser Activity Logger | Singly Linked List | Append/Traverse | O(1) | O(n) | O(n) |
| 3 | Live Monitoring Stream | Queue (FIFO) | Enqueue/Dequeue | O(1) | O(1) | O(n) |
| 4 | Identity Verification | Hash Map | Hashing/Lookup | O(1) avg | O(1) avg | O(n) |
| 5 | Suspicion Ranking | Max-Heap | Push/Pop/Peek | O(log n) | O(1) peek | O(n) |
| 6 | Network Monitoring | Graph (Adj. List) | BFS/DFS | O(1) edge | O(V+E) | O(V+E) |
| 7 | Connection Health | Weighted Graph | Dijkstra | O(1) edge | O((V+E)log V) | O(V+E) |
| 8 | Smart Grading | Min-Heap | Push/Pop/Peek | O(log n) | O(1) peek | O(n) |

Where:
- **L** = Length of a word
- **N** = Number of words
- **n** = Number of elements
- **V** = Number of vertices (nodes)
- **E** = Number of edges

---

## 5. Module Design Details

### 5.1 Module 1: Banned Word Detection (Trie)

**Problem**: Scanning student screen text, browser searches, and clipboard content for thousands of forbidden words in real-time.

**Why Trie?**
- A Trie (prefix tree) stores words character-by-character, sharing common prefixes.
- Each node has up to 26 children (one for each lowercase letter).
- Insertion and search are both O(L) where L is the word length — independent of how many words are stored.
- Prefix matching (`startsWith`) naturally supports detection of partial typing (e.g., detecting "che" as the beginning of "cheat").
- Far superior to linear scan (O(N×L)) or hash-based approaches (no prefix support).

**Key Operations**:
- `insertWord(word)` — Traverse/create nodes for each character
- `searchWord(word)` — Traverse and check `isEndOfWord`
- `startsWith(prefix)` — Traverse without checking end flag
- `detectBannedWordsInText(text)` — Split text into words, search each

**Complexity**: O(L) per word for insert and search. O(N×L) space for N words of average length L.

---

### 5.2 Module 2: Browser Activity Logger (Linked List)

**Problem**: Tracking every student action during an exam in exact chronological order, with the ability to replay the timeline.

**Why Singly Linked List?**
- New activities are always appended to the end — O(1) with a tail pointer.
- No random access needed; only sequential traversal for timeline display and replay.
- Dynamic size; no need to pre-allocate a fixed array.
- Each node stores action, timestamp, details, and a pointer to the next node.

**Key Operations**:
- `addActivity(action, timestamp, details)` — Create new node, link at tail
- `displayTimeline()` — Traverse from head to tail, print each node
- `replayActivities()` — Step-by-step traversal with delays

**Complexity**: O(1) insert, O(n) traversal, O(n) space.

---

### 5.3 Module 3: Live Monitoring Stream (Queue)

**Problem**: Processing incoming monitoring events (webcam frames, mouse clicks, audio warnings) in the exact order they arrive.

**Why Queue (FIFO)?**
- Events must be processed in arrival order — First In, First Out.
- O(1) enqueue (add event) and dequeue (process event).
- Natural model for stream processing pipelines.
- Using `std::queue` from STL, which wraps a deque for efficient operations.

**Key Operations**:
- `addEvent(event)` — Push to back of queue
- `processNextEvent()` — Pop from front, return the event
- `showPendingEvents()` — Copy queue and display without modifying

**Complexity**: O(1) per enqueue/dequeue, O(n) space.

---

### 5.4 Module 4: Student Identity Verification (Hash Map)

**Problem**: Instantly verifying student identity by Student ID or Registration Number during exam check-in.

**Why unordered_map (Hash Table)?**
- Hash-based lookup provides O(1) average-case access.
- Two separate maps enable search by either Student ID or Registration Number.
- Scales efficiently to thousands of students without performance degradation.
- Built-in collision handling via chaining in STL implementation.

**Key Operations**:
- `addStudent(student)` — Insert into both maps
- `verifyByStudentId(id)` — Look up in ID map
- `verifyByRegistration(regNum)` — Look up in registration map

**Complexity**: O(1) average insert and lookup, O(n) space.

---

### 5.5 Module 5: Suspicion Ranking (Max-Heap)

**Problem**: Ranking students from most suspicious to least suspicious based on accumulated anomaly scores in real-time.

**Why Max-Heap (priority_queue)?**
- The most suspicious student (highest score) is always at the top — O(1) access.
- O(log n) insertion and extraction maintain heap property automatically.
- As scores update, rebuilding the heap is efficient.
- Natural priority ordering: higher suspicion = higher priority.

**Suspicion Score Factors**:
- Tab switching: +5 per switch
- Banned word detected: +20 per word
- Multiple faces: +30 per detection
- Long inactivity: +15 per occurrence
- Audio anomaly: +25 per detection

**Key Operations**:
- `addSuspicionScore(id, name, score)` — Add to score map
- `updateSuspicionScore(id, delta, reason)` — Increment existing score
- `displayRanking()` — Build heap from map, display in order

**Complexity**: O(log n) per heap operation, O(n) space.

---

### 5.6 Module 6: Network Monitoring (Graph + BFS)

**Problem**: Modeling connections between students, exam servers, and monitoring nodes to detect suspicious clusters of students sharing proxy servers.

**Why Graph (Adjacency List) + BFS?**
- Graphs naturally model networks of connections.
- Adjacency list is space-efficient for sparse networks: O(V+E).
- BFS (Breadth-First Search) finds all connected components in O(V+E).
- Connected components reveal clusters — a large cluster of students connected through a proxy is suspicious.

**Key Operations**:
- `addConnection(node1, node2)` — Add undirected edge
- `displayNetwork()` — Print adjacency list
- `findConnectedComponents()` — BFS from each unvisited node
- `detectSuspiciousClusters(threshold)` — Flag components above size threshold

**Complexity**: O(V+E) for BFS, O(V+E) space.

---

### 5.7 Module 7: Connection Health (Weighted Graph + Dijkstra)

**Problem**: Finding the lowest-latency route between exam servers and detecting unstable connections.

**Why Weighted Graph + Dijkstra's Algorithm?**
- Edge weights represent latency (ms) between servers.
- Dijkstra's algorithm finds the shortest (minimum total weight) path from source to destination.
- Uses a min-heap (priority_queue) for efficient next-node selection: O((V+E) log V).
- Path reconstruction via a `previousNode` map traces the optimal route.

**Key Operations**:
- `addServerLink(s1, s2, latency)` — Add weighted undirected edge
- `findShortestPath(source, dest)` — Dijkstra's with path reconstruction
- `detectUnstableConnections(threshold)` — Flag edges above latency limit

**Complexity**: O((V+E) log V) for Dijkstra, O(V+E) space.

---

### 5.8 Module 8: Smart Grading Distributor (Min-Heap)

**Problem**: Assigning completed exams to graders in a load-balanced manner, always assigning to the least busy grader.

**Why Min-Heap?**
- The grader with the smallest workload is always at the top — O(1) access.
- After assigning an exam, pop the grader, increment load, push back — O(log n).
- Automatically maintains balanced distribution across all graders.
- Using `priority_queue` with `greater<>` comparator for min-heap behavior.

**Key Operations**:
- `addGrader(name, id)` — Push grader with load=0
- `assignExam(examId, studentName)` — Pop min, increment, push back
- `displayWorkload()` — Show all graders with visual load bars

**Complexity**: O(log n) per assignment, O(n) space.

---

## 6. Class Diagram

```
┌─────────────────────┐    ┌─────────────────────┐
│     TrieNode        │    │    Student           │
├─────────────────────┤    ├─────────────────────┤
│ children[26]        │    │ studentId            │
│ isEndOfWord         │    │ name                 │
├─────────────────────┤    │ registrationNumber   │
│ TrieNode()          │    │ email                │
└─────────────────────┘    │ suspicionScore       │
                           └─────────────────────┘
┌─────────────────────┐
│  ActivityNode       │    ┌─────────────────────┐
├─────────────────────┤    │  MonitorEvent        │
│ action              │    ├─────────────────────┤
│ timestamp           │    │ eventType            │
│ details             │    │ timestamp            │
│ next                │    │ details              │
└─────────────────────┘    │ severity             │
                           └─────────────────────┘
┌─────────────────────┐
│  GraphEdge          │    ┌─────────────────────┐
├─────────────────────┤    │    Grader            │
│ destination         │    ├─────────────────────┤
│ weight              │    │ graderId             │
└─────────────────────┘    │ name                 │
                           │ currentLoad          │
┌─────────────────────┐    │ operator>()          │
│  SuspicionEntry     │    └─────────────────────┘
├─────────────────────┤
│ studentId           │
│ studentName         │
│ suspicionScore      │
│ operator<()         │
└─────────────────────┘

┌───────────────────────────────────────────────────────────────────┐
│                      Module Classes                               │
├──────────────────┬──────────────────┬─────────────────────────────┤
│ BannedWordDetect │ ActivityLogger   │ MonitoringStreamProcessor   │
│ IdentityVerifier │ SuspicionRanker  │ NetworkMonitor              │
│ ConnectionHealth │ GradingDistribut │                             │
└──────────────────┴──────────────────┴─────────────────────────────┘
```

---

## 7. Object-Oriented Design Principles

1. **Encapsulation**: Each module is a self-contained class with private data and public interface.
2. **Single Responsibility**: Each class handles exactly one concern (e.g., BannedWordDetector only handles word detection).
3. **Separation of Concerns**: Data models (models/), data structures (include/), business logic (modules/), and presentation (utils/) are in separate directories.
4. **Clean Code**: Meaningful variable names, self-documenting function names, minimal comments.
5. **Modularity**: Each module can be tested and demonstrated independently.

---

## 8. Future Enhancements

### 8.1 AI Face Recognition
- Integrate OpenCV for real-time face detection and recognition.
- Compare webcam feed against registered student photo.
- Flag when face doesn't match registered student.

### 8.2 Machine Learning Cheating Prediction
- Train a classifier on historical cheating data.
- Features: tab switch frequency, typing patterns, time spent per question.
- Predict probability of cheating before exam ends.

### 8.3 Real-Time Anomaly Detection
- Use streaming algorithms (sliding window, exponential moving average).
- Detect sudden spikes in activity or unusual patterns.
- Trigger immediate alerts for human reviewers.

### 8.4 Distributed Monitoring
- Deploy monitoring agents across multiple servers.
- Use message queues (RabbitMQ, Kafka) for event distribution.
- Handle thousands of concurrent exam sessions.

### 8.5 Cloud Deployment
- Containerize with Docker, orchestrate with Kubernetes.
- Auto-scale monitoring capacity based on exam load.
- Use cloud databases (MongoDB, PostgreSQL) for persistent storage.

### 8.6 Browser Extension Integration
- Develop a browser extension for secure exam delivery.
- Lock down browser during exam (prevent new tabs, disable copy-paste).
- Stream browser events directly to monitoring pipeline.

---

## 9. Conclusion

ExamGuard demonstrates the practical application of 8 fundamental data structures and algorithms in solving a real-world problem. Each module is designed to be:

- **Educational**: Easy to understand and explain during a viva.
- **Modular**: Can be extended or modified independently.
- **Professional**: Industry-quality code structure and formatting.
- **Demonstrable**: Complete with sample data and formatted output.

The system successfully addresses all 8 challenges outlined in the problem statement, using the most appropriate data structure for each specific requirement.
