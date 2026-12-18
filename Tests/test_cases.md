# CS212 – Test Cases & Verification Results
## Project: Bug Tracking Desk (Topic 48)

> Compiled with `g++ -std=c++17 -Wall -Wextra main.cpp -o bug_desk.exe` (0 errors, 0 warnings) and executed against the compiled binary across all 23 test cases.

---

## 1. Empty Structure Tests

| Test ID | Category | Steps / Inputs | Expected Result (from Source Code) | Actual Result (Observed) | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Empty Structure | Launch app -> choose `2` (Triage next bug) | Prints: `The triage queue is empty, nothing to triage.` | Printed: `The triage queue is empty, nothing to triage.` (See `empty queue.png`) | **Pass** |
| **TC-02** | Empty Structure | Launch app -> choose `5` (Undo last status change) | Prints: `Nothing to undo, the history is empty.` | Printed: `Nothing to undo, the history is empty.` (See `empty status.png`) | **Pass** |
| **TC-03** | Empty Structure | Launch app -> choose `6` -> enter `101` | Prints: `Bug 101 not found (0 comparisons).` | Printed: `Bug 101 not found (0 comparisons).` (See `empty status.png`) | **Pass** |
| **TC-04** | Empty Structure | Launch app -> choose `8` -> enter `101` | Prints: `Bug 101 not found.` | Printed: `Bug 101 not found.` | **Pass** |
| **TC-05** | Empty Structure | Launch app -> choose `9`, `10`, `11`, `12`, `13`, `14`, `15` | Each prints its empty-state message (`There are no bugs yet.`, `The tree is empty.`, `The triage queue is empty.`, `No status changes recorded.`, `No developer assignments yet.`). | Printed exact empty-state message for each of options `9`–`15`. | **Pass** |
| **TC-06** | Empty Structure | Launch app -> choose `17` (Desk status) | Shows `0` for all 4 structures with `[empty]` tags and BST height `0`. | Printed `0` for all 4 structures with `[empty]` and `height 0`. | **Pass** |

---

## 2. Invalid Data & Validation Tests

| Test ID | Category | Steps / Inputs | Expected Result (from Source Code) | Actual Result (Observed) | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-07** | Invalid Input | At main menu, enter `abc`, then `-1`, then `99`, then `17` | Rejects `abc`, `-1`, and `99` with `Invalid input. Enter a whole number from 0 to 18.` without crashing or looping infinitely; executes `17` when entered. | Printed `Invalid input. Enter a whole number from 0 to 18.` for each invalid choice, then executed `17` cleanly. | **Pass** |
| **TC-08** | Invalid Text | Choose `1` -> ID `200` -> press Enter (blank title) -> enter >40-char title -> enter `"Login bug"` -> severity `3` | Rejects empty title (`This field cannot be empty.`), rejects >40 chars (`Too long, the limit is 40 characters.`), accepts `"Login bug"`. | Rejected blank and >40-char titles with exact messages; accepted `"Login bug"` (`Bug 200 saved... position 1`). | **Pass** |
| **TC-09** | Duplicate ID | Choose `1` -> ID `200` again | Immediately prints: `A bug with ID 200 already exists.` and returns to menu. | Printed: `A bug with ID 200 already exists.` (See `empty status.png`) | **Pass** |
| **TC-10** | Invalid Workflow Transition | Report Bug `201` (`New`) -> choose `3` (Assign) for `201`, then choose `4` (Update status) for `201` | Option `3` prints `Bug 201 is still in the triage queue. Triage it first.`; Option `4` prints `This bug is waiting in the triage queue. Use option 2.` | Printed exact messages blocking premature assignment and status update. | **Pass** |
| **TC-11** | Disallowed Status Jump | Triage `201` and assign to `"Ali"` (`Assigned`) -> choose `4` -> ID `201` -> enter `4` (`Resolved`) | Prints: `Not allowed: Assigned -> Resolved.` (must move `Assigned -> In Progress -> Resolved`). | Printed: `Current status: Assigned` then `Not allowed: Assigned -> Resolved.` | **Pass** |

---

## 3. Boundary & Single-Item Tests

| Test ID | Category | Steps / Inputs | Expected Result (from Source Code) | Actual Result (Observed) | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-12** | Boundary (Min/Max ID) | Choose `1` -> ID `1` -> `"Min ID bug"` -> `1`; then choose `1` -> ID `999999` -> `"Max ID bug"` -> `4` | Both accepted; `readInt` enforces `[1, 999999]`. | Both `1` and `999999` saved to BST and queued (`position 1`, `position 2`). | **Pass** |
| **TC-13** | Single-Node BST | Fresh run -> add only Bug `500` -> choose `10` (Traversals) & `8` (Delete `500`, `y`) | Option `10` prints `500` for Inorder/Preorder/Postorder, `Nodes: 1, height: 1`. Option `8` deletes root cleanly; `17` returns to `0` / `[empty]`. | Option `10` printed `500` for all 3 traversals (`Nodes: 1, height: 1`); option `8` deleted root and `17` showed all `0 [empty]`. | **Pass** |
| **TC-14** | Full Queue Capacity (`10`) | Fresh run -> load sample (`18` adds 6 bugs) -> add 4 more bugs (`201..204`) -> check `17` -> try adding an 11th bug (`205`) | Option `17` shows `Triage queue : 10 of 10  [full]`. Adding `205` is blocked with `The triage queue is full (10). Triage a bug first.` | Option `17` printed `Triage queue : 10 of 10 [full]`; `205` was rejected with `The triage queue is full (10). Triage a bug first.` | **Pass** |
| **TC-15** | Undo Blocked When Queue Full | Continuing from **TC-14**: triage 1 (`2`, now 9/10), add 1 new bug (`206`, now 10/10), then choose `5` (Undo) | Since top of stack is `New -> Triaged` and `triageQueue.isFull()` is true, prints: `Cannot undo: the triage queue is full.` | Printed: `Cannot undo: the triage queue is full.` | **Pass** |

---

## 4. Normal Operations & End-to-End Integration Tests

| Test ID | Category | Steps / Inputs | Expected Result (from Source Code) | Actual Result (Observed) | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-16** | Normal Lifecycle (CRUD + Workflow) | Fresh run -> `18` (Load sample) -> `2` (Triage `105`, keep severity `0`, assign `"Sara"`) -> `4` (ID `105` -> `3` In Progress) -> `4` (ID `105` -> `4` Resolved) -> `4` (ID `105` -> `5` Closed) | Bug `105` moves cleanly through `New -> Triaged -> Assigned -> In Progress -> Resolved -> Closed`; `history` records each step; `16` (Trace `105`) shows BST `Closed`, Queue `not in the queue`, List `assigned to Sara`, Stack `5 status change(s)`. | `16` printed: `Tree: found in 1 step(s), status Closed, severity Critical`, `Queue: not in the queue`, `List: assigned to Sara`, `Stack: 5 status change(s) in the history`. | **Pass** |
| **TC-17** | Reassign & Workload Report | Assign Bug `101` to `"Sara"` and Bug `110` to `"Omar"`, then reassign `110` to `"Sara"` via option `3`, then choose `13` and `15` | Option `13` shows updated developer `"Sara"` for `110`; Option `15` prints unique developers (`Sara: 3` with `105` also assigned to Sara) without duplicate developer rows. | Option `13` showed `105 -> Sara`, `101 -> Sara`, `110 -> Sara`; Option `15` printed `Sara 3`. | **Pass** |
| **TC-18** | Undo Synchronization (`Stack` + `LinkedList` + `Queue` + `BST`) | Fresh run -> Report Bug `300` -> Triage `300` (skip dev) -> Assign `300` to `"Nour"` (`3`) -> choose `5` (Undo) twice | 1st Undo removes `300` from `LinkedList` and restores status to `Triaged`. 2nd Undo enqueues `300` back to `Queue` and restores status to `New`. | 1st Undo removed `300` from list (`back to Triaged`); 2nd Undo returned `300` to queue (`back to New`). | **Pass** |
| **TC-19** | Synchronized Delete Across All 4 Structures | Choose `8` -> ID `105` -> `y`, then choose `16` -> ID `105` | Option `8` prints counts removed from BST, Queue, LinkedList, and Stack; Option `16` confirms `Bug 105 is not in the tree, so it is not tracked anywhere.` | Option `8` removed `105` from tree, list, and history; Option `16` printed `Bug 105 is not in the tree, so it is not tracked anywhere.` (See `deleting.png`) | **Pass** |

---

## 5. Searching, Traversals & Merge Sort Tests

| Test ID | Category | Steps / Inputs | Expected Result (from Source Code) | Actual Result (Observed) | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-20** | BST Search & Comparisons | Fresh run -> `18` (inserts `105, 101, 110, 103, 120, 108`) -> choose `6` for `105` (root) and `103` (depth 3) | `105` found in `1 comparison(s)`; `103` found in `3 comparison(s)`. | `105` printed `Found after 1 comparison(s).`; `103` printed `Found after 3 comparison(s).` (See `traversal.png`) | **Pass** |
| **TC-21** | BST Traversals | Continuing from **TC-20** -> choose `10` | `Inorder`: `101 103 105 108 110 120`; `Preorder`: `105 101 103 110 108 120`; `Postorder`: `103 101 108 120 110 105`; `Nodes: 6, height: 3`. | Printed exact Inorder, Preorder, Postorder sequences and `Nodes: 6, height: 3`. (See `traversal.png`) | **Pass** |
| **TC-22** | Stable Merge Sort by Severity | Continuing from **TC-20** -> choose `14` | Prints bugs ordered descending by severity (`Critical` -> `High` -> `Medium` -> `Low`); ties (`105` & `120` Critical; `108` & `110` Medium) appear in ascending ID order. | Printed `105 (Critical)`, `120 (Critical)`, `103 (High)`, `108 (Medium)`, `110 (Medium)`, `101 (Low)`. (See `traversal.png`) | **Pass** |
| **TC-23** | Safe Exit & EOF Recovery | Choose `0` (Exit) on one run; close stdin (EOF) on another run | `0` prints `Goodbye.` and exits with code `0`; EOF throws `InputEnded`, prints `Input ended, closing the program.`, and exits cleanly. | Both printed exact messages and exited with return code `0`. (See `deleting.png`) | **Pass** |
