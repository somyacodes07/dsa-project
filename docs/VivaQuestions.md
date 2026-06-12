# ExamGuard — Viva Questions and Answers

## General Questions

### Q1: What is ExamGuard?
**A**: ExamGuard is an Online Exam Proctoring Anomaly Flag System built in C++. It uses 8 different data structures and algorithms to solve 8 real-world challenges in online exam monitoring — from detecting banned words to routing network traffic and load-balancing grading assignments.

### Q2: How many modules does ExamGuard have and what does each solve?
**A**: ExamGuard has 8 modules:
1. Banned Word Detection (Trie) — detects forbidden words in real-time
2. Activity Logger (Linked List) — tracks student browser activity sequentially
3. Monitoring Stream (Queue) — processes monitoring events in FIFO order
4. Identity Verifier (Hash Map) — instant student lookup by ID or registration
5. Suspicion Ranker (Max-Heap) — ranks students by suspicion score
6. Network Monitor (Graph + BFS) — detects proxy-sharing student clusters
7. Connection Health (Dijkstra) — finds lowest-latency server routes
8. Grading Distributor (Min-Heap) — load-balanced exam assignment

### Q3: What programming paradigm does ExamGuard use?
**A**: Object-Oriented Programming (OOP). Each module is a separate class with encapsulated data (private members) and public methods. We also use structs for data models (Student, MonitorEvent, Grader) and separate header/source files for modularity.

### Q4: Why C++ for this project?
**A**: C++ provides: (1) full control over memory through pointers (needed for Trie, Linked List), (2) STL containers like `priority_queue`, `queue`, `unordered_map` for standard data structures, (3) high performance for real-time monitoring, and (4) object-oriented features for modular design.

---

## Module 1: Banned Word Detection (Trie)

### Q5: What is a Trie?
**A**: A Trie (prefix tree) is a tree-like data structure where each node represents a character. Words that share common prefixes share the same path from the root. Each node has up to 26 children (for a-z), and a boolean flag `isEndOfWord` marks complete words.

### Q6: Why did you choose a Trie over a Hash Set for banned word detection?
**A**: While a Hash Set provides O(1) lookup, a Trie additionally supports prefix matching — we can detect partial typing like "che" matching the beginning of "cheat". This is critical for real-time detection as students type. A Hash Set cannot do prefix matching efficiently.

### Q7: What is the time complexity of insertion and search in a Trie?
**A**: Both insertion and search are O(L) where L is the length of the word. This is independent of the total number of words stored — even with thousands of banned words, each lookup takes only as long as the word itself.

### Q8: How does the `detectBannedWordsInText` function work?
**A**: It splits the input text into individual words, cleans each word (removes non-alphabetic characters and converts to lowercase), then searches each cleaned word in the Trie. All matching banned words are collected and returned as a vector.

### Q9: What is the space complexity of a Trie?
**A**: O(N × L) in the worst case, where N is the number of words and L is the average word length. However, words sharing common prefixes share nodes, so actual space usage is often much less.

---

## Module 2: Activity Logger (Linked List)

### Q10: Why a Linked List instead of an array for activity logging?
**A**: A linked list provides: (1) O(1) append with a tail pointer — no need to resize, (2) dynamic size — grows as activities are logged without pre-allocation, (3) preserves exact insertion order naturally, and (4) no wasted space from unused array capacity.

### Q11: What type of linked list did you use and why?
**A**: A singly linked list with both head and tail pointers. We only need forward traversal (displaying timeline in order), so doubly linked list is unnecessary overhead. The tail pointer enables O(1) append.

### Q12: How does the replay feature work?
**A**: Replay traverses the linked list from head to tail, printing each activity with a 300ms delay between entries using `std::this_thread::sleep_for`. This simulates real-time playback of the student's activity timeline.

### Q13: What happens to the linked list memory when the logger is destroyed?
**A**: The destructor traverses the list from head to tail, deleting each node one by one. This prevents memory leaks by ensuring every dynamically allocated `ActivityNode` is freed.

---

## Module 3: Monitoring Stream (Queue)

### Q14: Why is a Queue (FIFO) appropriate for monitoring events?
**A**: Monitoring events must be processed in the exact order they arrive — a webcam frame captured at 10:00:01 should be processed before a keyboard event at 10:00:03. A queue's First-In-First-Out property guarantees this ordering. Both enqueue and dequeue are O(1).

### Q15: What is the difference between a Queue and a Stack?
**A**: A Queue is FIFO (First In, First Out) — the first element added is the first to be removed. A Stack is LIFO (Last In, First Out) — the last element added is the first removed. For monitoring, we need FIFO because older events should be processed first.

### Q16: How do you display pending events without modifying the queue?
**A**: We create a copy of the queue (`std::queue<MonitorEvent> tempQueue = eventQueue`), then iterate by popping from the copy. The original queue remains unmodified.

---

## Module 4: Identity Verification (Hash Map)

### Q17: What is hashing and how does `unordered_map` use it?
**A**: Hashing converts a key (like "STU001") into an array index using a hash function. `unordered_map` uses this to store key-value pairs in buckets. When we look up a key, the hash function computes the bucket directly — O(1) average access without searching through all entries.

### Q18: Why do you use two separate hash maps?
**A**: We need to search by either Student ID or Registration Number. Having two maps — `studentById` and `studentByRegistration` — enables O(1) lookup by either key. Without the second map, searching by registration would require O(n) linear scan.

### Q19: What is the worst-case time complexity of hash map operations?
**A**: O(n) in the worst case — when all keys hash to the same bucket, causing a chain. However, with a good hash function (which STL provides), collisions are rare and the amortized expected time is O(1).

### Q20: What happens if you try to verify a student who doesn't exist?
**A**: The `verifyByStudentId` or `verifyByRegistration` function returns `false`, as the `find` function returns `end()` when the key is not found. We check `find(key) != end()` to determine existence.

---

## Module 5: Suspicion Ranking (Max-Heap)

### Q21: What is a Max-Heap?
**A**: A Max-Heap is a complete binary tree where each parent node has a value greater than or equal to its children. The maximum element is always at the root. In C++ STL, `priority_queue` implements a max-heap by default.

### Q22: How does the suspicion ranking work internally?
**A**: We maintain a map of student scores. When displaying rankings, we build a `priority_queue` (max-heap) from all entries. The heap automatically orders students by suspicion score — extracting elements gives us highest-to-lowest order.

### Q23: Why rebuild the heap each time instead of maintaining it?
**A**: Because `priority_queue` doesn't support updating an existing element's priority. When a score changes, we update the map and rebuild the heap for display. For a beginner-friendly implementation, this is simpler than implementing a custom decrease-key operation.

### Q24: What factors contribute to the suspicion score?
**A**: Tab switching (+5), banned word detection (+20), multiple faces in webcam (+30), long inactivity period (+15), and audio anomalies like conversation detection (+25).

---

## Module 6: Network Monitoring (Graph)

### Q25: What is an adjacency list and why is it used here?
**A**: An adjacency list represents a graph by storing, for each node, a list of its neighbors. We use `unordered_map<string, vector<string>>`. It is space-efficient at O(V+E) compared to an adjacency matrix at O(V²), especially for sparse networks where most nodes aren't directly connected.

### Q26: How does BFS detect connected components?
**A**: Starting from an unvisited node, BFS explores all reachable nodes using a queue, marking each as visited. All nodes visited in one BFS run form a connected component. We repeat for remaining unvisited nodes to find all components.

### Q27: What is a "suspicious cluster" in this context?
**A**: A connected component in the network graph that exceeds a size threshold. If 4+ students are connected through a shared proxy server, it suggests they may be collaborating or using the same proxy to cheat.

### Q28: What is the time complexity of finding all connected components?
**A**: O(V + E) where V is the number of nodes and E is the number of edges. BFS visits each node and edge exactly once across all component searches.

---

## Module 7: Connection Health (Dijkstra)

### Q29: Explain Dijkstra's Algorithm.
**A**: Dijkstra's algorithm finds the shortest path from a source node to all other nodes in a weighted graph (with non-negative weights). It uses a min-heap to always process the node with the smallest known distance next. For each node, it relaxes all edges — if going through the current node provides a shorter path to a neighbor, we update the neighbor's distance.

### Q30: How do you reconstruct the actual path, not just the distance?
**A**: We maintain a `previousNode` map that records, for each node, which node it was reached from. After Dijkstra finishes, we trace back from the destination through `previousNode` entries until we reach the source, then reverse the result to get the path in order.

### Q31: What does "relaxation" mean in Dijkstra's context?
**A**: Relaxation is the step where we check if a shorter path exists. For an edge (u, v) with weight w: if `distance[u] + w < distance[v]`, we update `distance[v] = distance[u] + w` and record `previousNode[v] = u`. We "relax" the distance estimate.

### Q32: Why can't Dijkstra's algorithm handle negative edge weights?
**A**: Because Dijkstra assumes that once a node is processed (dequeued from the min-heap), its shortest distance is finalized. Negative edges could provide shorter paths through already-processed nodes, violating this assumption.

---

## Module 8: Grading Distributor (Min-Heap)

### Q33: How does the Min-Heap ensure load balancing?
**A**: The grader with the minimum current workload is always at the top of the min-heap. When assigning an exam, we pop this grader (O(1)), increment their load, and push them back (O(log n)). This guarantees the next assignment also goes to the then-least-busy grader.

### Q34: What is the difference between a Min-Heap and a Max-Heap in STL?
**A**: STL's `priority_queue` is a max-heap by default (`top()` returns the largest). For a min-heap, we use `priority_queue<T, vector<T>, greater<T>>`, which makes `top()` return the smallest element. We use `greater<Grader>` which requires the `operator>` in the Grader struct.

### Q35: What happens after 12 exams are assigned to 4 graders?
**A**: Each grader gets exactly 3 exams (12 ÷ 4 = 3). The min-heap ensures perfect distribution because after each assignment, the assigned grader's load increases and they sink in the heap, making other graders rise to the top.

---

## Advanced Questions

### Q36: How would you make ExamGuard support concurrent users?
**A**: Use multi-threading with `std::thread` or `std::async`. Each module would need mutex locks (`std::mutex`) to protect shared data structures. The monitoring stream processor could use a thread-safe queue with condition variables.

### Q37: How would you persist data across sessions?
**A**: Serialize data structures to files. For example, write the Trie's words to a text file on shutdown and reload on startup. Student data could be stored in CSV or JSON. For production, use a database (SQLite for local, PostgreSQL for server).

### Q38: What design patterns does ExamGuard use?
**A**: (1) **Singleton** potential for shared utilities, (2) **Strategy** pattern — each module is a strategy for solving a specific problem, (3) **Observer** potential — modules could notify each other of anomalies, (4) **Factory** potential — creating different types of monitoring events.

### Q39: Compare the space usage of all your data structures.
**A**: Hash Map uses the most overhead per element (hash buckets, load factor management). Trie uses the most total space (26 pointers per node). Linked List and Queue have minimal per-element overhead (one pointer per node). Heaps are the most space-efficient (stored as arrays internally). Graphs depend on density — sparse graphs with adjacency lists use O(V+E), dense graphs would benefit from adjacency matrices.

### Q40: If you could add one more module, what would it be?
**A**: A **Real-Time Anomaly Detector** using a sliding window over the monitoring stream. It would track the frequency of suspicious events in a time window (e.g., last 5 minutes) using a deque. If the frequency exceeds a threshold, it triggers an immediate alert. This combines the Queue and Heap concepts for a practical extension.
