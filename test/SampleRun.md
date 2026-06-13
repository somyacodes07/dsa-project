# ExamGuard — Sample Run Walkthrough

This document guides you through a typical simulation run of the ExamGuard Online Exam Proctoring Anomaly Flag System. It explains the inputs used in [sample_input.txt](file:///Users/somyajeet/Git/college%20projects/dsa_project/test/sample_input.txt) and the outputs generated in [sample_output.txt](file:///Users/somyajeet/Git/college%20projects/dsa_project/test/sample_output.txt).

---

## Simulation Scenario Overview

The walkthrough simulates a real-life remote exam lifecycle involving two personas:
1. **Student (Aarav Sharma — `STU001`)**: Logs in, types an exam answer containing banned words (cheating keywords), switches tabs to simulate window focus loss, views their active session logs, and submits the exam.
2. **Admin / Proctor (Dr. Rajesh Kumar)**: Logs in to the control dashboard, checks the suspicion ranking heap to see if any student was flagged, views the grader workload distribution to verify that Aarav's exam was assigned to the least busy grader, and logs out.

---

## Step-by-Step Simulation Inputs

Below are the sequence of inputs fed to the program during execution:

| Menu Screen | Selection/Input | Description |
|-------------|-----------------|-------------|
| **Welcome Screen** | `1` | Selects **Student Portal (Simulate Exam Taking)** |
| **Student Portal** | `1` | Selects **Log In with Student ID** |
| **Authentication ID** | `STU001` | Enters ID for preloaded student *Aarav Sharma* |
| **Exam Session** | `1` | Selects **Type Exam Answer** |
| **Answer Entry** | `A stack is a LIFO data structure. Applications include function calls, backtracking, and undo features. However, do not cheat or search on google.` | Types response containing banned keywords: `"cheat"` and `"google"` |
| **Exam Session** | `3` | Selects **Simulate Tab Switch (Window Focus Loss)** |
| **Exam Session** | `5` | Selects **View Active Session Status & Activity Log** |
| **Exam Session** | `7` | Selects **Submit Exam and End Session** |
| **Student Portal** | `3` | Back to **Main Menu** |
| **Welcome Screen** | `2` | Selects **Admin / Proctor Dashboard** |
| **Admin Login** | `admin`<br>`examguard2026` | Enters credentials for administrator |
| **Proctor Dashboard** | `1` | Selects **View Live Student Suspicion Heap (Max-Heap)** |
| **Proctor Dashboard** | `4` | Selects **Review Grader Workload Distribution (Min-Heap)** |
| **Proctor Dashboard** | `6` | Selects **Log Out** |
| **Welcome Screen** | `4` | Selects **Exit** |

---

## Behind-the-Scenes Module Actions

### 1. Student Portal Authentication (Identity Verifier)
- **Data Structure**: Hash Map (`unordered_map`)
- **Action**: Look up `STU001` in the database. Instantly retrieves Aarav's registration data (`REG2024001`) in $O(1)$ time.

### 2. Typing Exam Answer (Trie Banned Word Detector)
- **Data Structure**: Trie
- **Action**: The user types an answer. The Trie scans the text and matches the words `"cheat"` and `"google"`. 
- **Consequence**:
  - Adds two flag warnings to the student's activity logger.
  - Updates the student's suspicion score: $+20$ for `"cheat"` and $+20$ for `"google"`.
  - Aarav's suspicion score increases from $15 \rightarrow 35 \rightarrow 55$.

### 3. Tab Switching (Activity Logger & Suspicion Ranker)
- **Data Structure**: Singly Linked List (Activity Logger) & Max-Heap (Suspicion Ranker)
- **Action**: Student switches tabs.
- **Consequence**:
  - Appends `Tab Switch Alert` to the Linked List timeline ($O(1)$ append).
  - Updates suspicion score by $+15$. Aarav's total suspicion score becomes $70$.

### 4. Session Status Review (Activity Logger)
- **Action**: Traverses the singly linked list to print a chronologically ordered student activity timeline.
- **Timeline Output**:
  1. `Session Started`
  2. `Banned Word Warning (cheat)`
  3. `Banned Word Warning (google)`
  4. `Tab Switch Alert`

### 5. Exam Submission (Smart Grading Distributor)
- **Data Structure**: Min-Heap (`priority_queue` with `greater<>`)
- **Action**: Aarav submits his exam. The distributor fetches the least busy grader from the top of the Min-Heap.
- **Consequence**:
  - `Dr. Mehta` (current load = 0) is chosen.
  - `Dr. Mehta`'s load increases to 1, and the grader is pushed back into the heap ($O(\log n)$).

### 6. Proctor Live Review (Max-Heap Suspicion Ranker)
- **Data Structure**: Max-Heap
- **Action**: Admin checks the suspicion heap.
- **Result**:
  - Aarav Sharma (`STU001`) is placed at the top of the list with a score of `70` (Threat Level: **HIGH**), ahead of `Vikram Singh` (Score: 45) and `Rahul Kumar` (Score: 30).
  - The proctor can immediately flag Aarav for manual review.

### 7. Workload Balancing Audit (Min-Heap Grading Distributor)
- **Action**: Admin checks grader workloads.
- **Result**: Displays the balanced workload queue, showing `Dr. Mehta` with 1 exam and all other graders with 0 exams.
