# CS212 – Data Structures Course Project
## Topic 48: Bug Tracking Desk

A menu-driven C++ console application that models an end-to-end software bug tracking desk using **manually implemented** data structures (`Stack`, `Queue`, `Singly Linked List`, `Binary Search Tree`) and **Merge Sort** without relying on ready-made STL containers (`std::stack`, `std::queue`, `std::list`, `std::map`, etc.).

---

## 1. Folder Structure

Keep the header subdirectories (`Bug/`, `Stack/`, `Queue/`, `LinkedList/`, `BST/`, `Sorting/`) in the same directory as `main.cpp` so relative `#include` directives resolve cleanly:

```text
Project CS.212/
├── README.md
├── main.cpp
├── Bug/
│   └── Bug.h
├── Stack/
│   └── Stack.h
├── Queue/
│   └── Queue.h
├── LinkedList/
│   └── LinkedList.h
├── BST/
│   └── BST.h
├── Sorting/
│   └── Sorting.h
├── Report/
│   └── CS212_BugTrackingDesk_Report.pdf
├── Screenshots/
│   └── (7 labeled console execution screenshots)
└── Tests/
    ├── Test Cases - Bug Tracking.pdf
    └── test_cases.md
```

---

## 2. Data Structures & Algorithm Mapping

| Component | File | Role in System |
| :--- | :--- | :--- |
| **Binary Search Tree (`BST`)** | `BST/BST.h` | Stores all `Bug` records keyed by unique `id` for fast lookup, update, deletion, and ordered traversal (`Inorder`, `Preorder`, `Postorder`). |
| **Queue (`Queue`)** | `Queue/Queue.h` | Circular array queue (`QUEUE_CAPACITY = 10`) holding IDs of newly reported bugs awaiting FIFO triage. |
| **Stack (`Stack`)** | `Stack/Stack.h` | Linked-node stack storing `StatusChange` records (`bugId`, `oldStatus`, `newStatus`) for LIFO Undo. |
| **Singly Linked List (`LinkedList`)** | `LinkedList/LinkedList.h` | Stores `Assignment` nodes mapping `bugId` to `developer` name, supporting workload counting and reassignment. |
| **Merge Sort (`Sorting`)** | `Sorting/Sorting.h` | Stable descending sort by `severity` (ties preserve ascending `id` order from `BST::toArray`). |

---

## 3. Prerequisites & Setup

- A C++ compiler supporting **C++11 or later** (e.g., `g++` via MinGW/GCC, Clang, or MSVC / Visual Studio / Code::Blocks).
- No external third-party libraries are required; only standard C++ headers (`<iostream>`, `<iomanip>`, `<string>`) are used.

---

## 4. How to Compile and Run

Open a terminal inside the project directory containing `main.cpp`:

### Using g++ (Windows / Linux / macOS)

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o bug_desk
```

Then run the executable:

- **Windows (PowerShell / CMD):**
  ```powershell
  .\bug_desk.exe
  ```
- **Linux / macOS:**
  ```bash
  ./bug_desk
  ```

> **Note:** Always compile `main.cpp` as the entry point. Do not compile individual `.h` files standalone, as `main.cpp` includes `Bug/Bug.h` before `Stack/Stack.h` and the other headers.

---

## 5. Main Menu Operations (Usage Guide)

1. **Report a new bug (`1`)**: Enter a unique Bug ID (`1–999999`), title (max 40 chars), and severity (`1=Low`, `2=Medium`, `3=High`, `4=Critical`). Inserts into `BST` and enqueues into `Queue`.
2. **Triage next bug (`2`)**: Dequeues the oldest bug from the triage `Queue` (FIFO), optionally adjusts severity, changes status to `Triaged` (pushed onto `Stack`), and optionally assigns a developer immediately.
3. **Assign or reassign a developer (`3`)**: Assigns a `Triaged` bug to a developer (adds node to `LinkedList` and sets status to `Assigned`) or updates the developer name if already assigned/in progress.
4. **Update bug status (`4`)**: Transitions status following valid workflow rules (`Assigned -> In Progress -> Resolved -> Closed`, or `Resolved -> In Progress` reopen) and logs each change to `Stack`.
5. **Undo last status change (`5`)**: Pops the top `StatusChange` from `Stack` (LIFO) and restores the previous status, keeping `Queue` and `LinkedList` synchronized.
6. **Search bug by ID (`6`)**: Searches the `BST` and prints the bug details along with the number of comparisons.
7. **Edit bug title or severity (`7`)**: Updates `title` or `severity` in place inside the `BST` without altering the unique `id`.
8. **Delete a bug (`8`)**: Prompts for confirmation (`y/n`) and removes the bug consistently from `BST`, `Queue`, `LinkedList`, and `Stack`.
9. **Show all bugs (`9`)**: Exports `BST` via inorder traversal and displays all bugs sorted ascending by ID.
10. **Show tree traversals (`10`)**: Prints `Inorder`, `Preorder`, and `Postorder` ID sequences, total node count, and tree height.
11. **Show triage queue (`11`)**: Displays bugs waiting in the FIFO triage queue.
12. **Show status history (`12`)**: Displays recorded status changes from newest to oldest (`Stack`).
13. **Show developer assignments (`13`)**: Displays all bug-to-developer assignments from oldest to newest (`LinkedList`).
14. **Severity report (`14`)**: Runs `Sorting::mergeSortBySeverity` on `BST` records and displays bugs from `Critical` down to `Low`.
15. **Developer workload report (`15`)**: Counts and prints total assigned bugs per developer.
16. **Trace a bug through all structures (`16`)**: Inspects a single Bug ID across `BST`, `Queue`, `LinkedList`, and `Stack` simultaneously.
17. **Desk status (`17`)**: Shows element counts, BST height, and `[empty]` / `[full]` flags for all four structures.
18. **Load sample data (`18`)**: Loads 6 predefined bugs (`105, 101, 110, 103, 120, 108`) for quick testing and live demonstration.
0. **Exit (`0`)**: Cleanly terminates the program.
