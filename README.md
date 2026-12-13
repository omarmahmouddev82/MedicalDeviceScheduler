# Medical Device Calibration Scheduler

CS212 Data Structures team project (idea 120). A C++17 application that manages the calibration workflow of medical devices, available as a **menu-driven console application** and as an optional **local web dashboard** (embedded C++ HTTP server + HTML/CSS page, opened in Chrome).

All four data structures are implemented manually with nodes/arrays and pointers. No `std::stack`, `std::queue`, `std::list`, `std::map` or ready-made tree is used for them.

## Data structures and algorithms

| Structure | Class | Role in the system | Main operations | Time |
|---|---|---|---|---|
| Binary Search Tree | `DeviceBST` | Registered devices, lookup by unique ID | insert, search, update, remove, in-order, pre-order, size | O(h): O(log n) average, O(n) worst case (the tree is not self-balancing) |
| Queue (FIFO) | `DeviceQueue` | Devices waiting for calibration | enqueue, dequeue, front, contains, size | O(1), `contains` O(n) |
| Stack (LIFO) | `Stack` | Recent calibration results | push, pop, peek, size | O(1) |
| Linked List | `CalibrationHistory` | Full calibration history | insert, search, delete, traverse, size, sort | search O(n), Bubble Sort O(n^2) |

**Searching / sorting (requirement R6):** linear search in the history list, and Bubble Sort of the history (Linked List). The choice is explained in the project report.

## How the system works
1. **Register device:** inserted into the BST (IDs are unique, duplicates are rejected).
2. **Add to waiting queue:** the device must exist in the BST, then it is enqueued.
3. **Start calibration:** the next waiting device is dequeued (FIFO).
4. **Record result:** the result is pushed onto the Stack (latest first) and inserted into the Linked List (full history).
5. **Review latest result:** the result is popped from the Stack; if it is "Failed", the device returns to the waiting queue for recalibration.
6. **View, search, sort:** recent results from the Stack, history search/sort from the Linked List, devices in in-order or pre-order from the BST.

## Requirements map (CS212 project guide)
| Req | What | Where |
|---|---|---|
| R1 | Manual implementation, no STL replacements | all `src/*.cpp` structure files |
| R2 | Stack: push, pop, peek, isEmpty, size | `Stack.hpp / Stack.cpp` |
| R3 | Queue: enqueue, dequeue, front, isEmpty, size | `Queue.hpp / Queue.cpp` |
| R4 | Linked List: insert, delete, search, traverse | `LinkedList.hpp / LinkedList.cpp` |
| R5 | BST: insert, delete, search, in-order, pre-order | `BST.hpp / BST.cpp` |
| R6 | Search and sort algorithm | `LinkedList.cpp` |
| R7-R9 | Menu, validation, integration | `main.cpp` (console), `server.cpp` + `web/` (dashboard) |
| R10 | Tests and Big-O | `tests/test.cpp` and the report |

## 📸 Screenshots & Execution Demo

### 1. Automated Unit & Integration Tests (51/51 Passed)
| BST, Circular Queue & Stack Tests | Linked List, Bubble Sort & Integration Tests |
| :---: | :---: |
| ![Tests Part 1](Screenshots/Tests_Part1_BST_Queue_Stack.png) | ![Tests Part 2](Screenshots/Tests_Part2_LinkedList_Integration_Pass.png) |

### 2. Console Application Workflow
| Main Menu & Device Registration (BST) | BST InOrder & PreOrder Traversals |
| :---: | :---: |
| ![Main Menu](Screenshots/Console_Main_Menu_And_Register.png) | ![BST Traversals](Screenshots/Console_BST_Display_Traversals.png) |

| Waiting Queue Display (FIFO) | Start Next Calibration (Dequeue) |
| :---: | :---: |
| ![Queue View](Screenshots/Console_Queue_View.png) | ![Queue Dequeue](Screenshots/Console_Queue_Start_Calibration.png) |

| Record Calibration Result (Stack + List) | Device Full Report (BST + Queue + List) |
| :---: | :---: |
| ![Record Result](Screenshots/Console_Record_Calibration_Result.png) | ![Device Report](Screenshots/Console_Device_Full_Report.png) |

| Review & Auto-Requeue Failed Device (Stack Pop) | Sort Calibration History (Bubble Sort) |
| :---: | :---: |
| ![Stack Pop](Screenshots/Console_Stack_Pop_Failed_Return.png) | ![Bubble Sort](Screenshots/Console_Bubble_Sort_History.png) |

### 3. Local C++ Web Dashboard (`http://localhost:8080`)
| Device Registry & Queue Overview | Live Calibration Results & Counters |
| :---: | :---: |
| ![Web Dashboard Main](Screenshots/Web_Dashboard_Main.png) | ![Web Dashboard Results](Screenshots/Web_Dashboard_Results.png) |

## Team
| Member | Name | Branch | Files | Job |
|---|---|---|---|---|
| 1 | Mohamed | `feature/stack` | `Stack.hpp`, `Stack.cpp` | Stack |
| 2 | Jana | `feature/queue` | `Queue.hpp`, `Queue.cpp` | Queue |
| 3 | Mustafa | `feature/linkedlist` | `LinkedList.hpp`, `LinkedList.cpp` | Linked List, search and sort |
| 4 | Malak | `feature/bst` | `BST.hpp`, `BST.cpp` | Binary Search Tree |
| 5 | Omar | `master` | `main.cpp`, `Device.hpp`, `server.cpp`, `web/`, `tests/` | Integration, input validation, web dashboard |

## Project structure
```text
MedicalDeviceScheduler/
  include/     Device.hpp, Stack.hpp, Queue.hpp, LinkedList.hpp, BST.hpp, httplib.h (third-party)
  src/         Stack.cpp, Queue.cpp, LinkedList.cpp, BST.cpp, main.cpp (console), server.cpp (web server)
  web/         index.html, style.css (dashboard, talks to server.cpp through REST endpoints)
  tests/       test.cpp (separate main, not part of the app build)
  Report/      project report (PDF or DOCX)
  Screenshots/ labeled screenshots used in the report
  .vscode/     shared VS Code tasks
```

## How to read this project
1. Read the `.hpp` files in `include/` first: they are the contract (function names, parameters, return types).
2. Read `src/main.cpp` (console flow) and `src/server.cpp` (web endpoints) to see how the four structures work together.
3. Read the `.cpp` of each structure.

## Requirements
- A C++17 compiler available as `g++` in the terminal.
  - **Windows:** MinGW-w64.
  - **macOS:** `xcode-select --install` (provides `g++` through Apple clang).
  - **Linux:** `sudo apt install g++`.
- Google Chrome (or any modern browser) for the web dashboard.

```bash
g++ --version
```

## Build and run
Run the commands from the `src/` directory.

### 1. Console application (main deliverable)

**Windows (PowerShell)**
```powershell
g++ -std=c++17 -Wall -Wextra main.cpp BST.cpp Queue.cpp Stack.cpp LinkedList.cpp -I../include -o main.exe
.\main.exe
```

**macOS / Linux**
```bash
g++ -std=c++17 -Wall -Wextra main.cpp BST.cpp Queue.cpp Stack.cpp LinkedList.cpp -I../include -o main
./main
```

### 2. Web dashboard (optional)

**Windows (PowerShell)**
```powershell
g++ -std=c++17 -D_WIN32_WINNT=0x0A00 server.cpp BST.cpp Queue.cpp Stack.cpp LinkedList.cpp -I../include -lws2_32 -o server.exe
.\server.exe
```

**macOS / Linux**
```bash
g++ -std=c++17 -pthread server.cpp BST.cpp Queue.cpp Stack.cpp LinkedList.cpp -I../include -o server
./server
```

Then open Chrome at `http://localhost:8080`. The dashboard and the console application use the same data structure classes. If the dashboard does not run on your machine, the console application is complete on its own.

Compiled files (`*.exe`, `main`, `server`) are not committed to the repository.

## Using the console menu
Type the option number and press Enter. A typical run is `1` -> `6` -> `8` -> `9` -> `13`.

| Option | Action |
|---|---|
| 1 - 5 | Register, search, update, delete and display devices |
| 6 - 8 | Add a device to the waiting queue, view the queue, start the next calibration |
| 9 | Record a calibration result (date as `YYYY-MM-DD`, result `1` = Passed or `2` = Failed) |
| 10 | View recent results, latest first |
| 11 - 12 | Display, search, delete and sort the calibration history |
| 13 | Review the latest result; a failed device returns to the waiting queue |
| 14 | Full report of one device: details, waiting status and calibration history |
| 0 | Exit |

A device that is in the waiting queue cannot be updated or deleted until its calibration starts.

## Tests
`tests/test.cpp` has its own `main()`, so it is built separately and without `main.cpp` / `server.cpp`. Run from the project root:

**Windows (PowerShell)**
```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test.cpp src/Stack.cpp src/Queue.cpp src/LinkedList.cpp src/BST.cpp -o tests.exe
.\tests.exe
```

**macOS / Linux**
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test.cpp src/Stack.cpp src/Queue.cpp src/LinkedList.cpp src/BST.cpp -o tests
./tests
```

## Screenshots & Execution Demo
All images are in [`Screenshots/`](Screenshots/).

**1. Main menu, registering device 101 (BST insert)**

![Main menu, registering device 101 (BST insert)](Screenshots/Console_Main_Menu_And_Register.png)

**2. Option 5: device count, in-order and pre-order traversals**

![Option 5: device count, in-order and pre-order traversals](Screenshots/Console_BST_Display_Traversals.png)

**3. Option 7: waiting queue in FIFO order**

![Option 7: waiting queue in FIFO order](Screenshots/Console_Queue_View.png)

**4. Option 8: the front device is dequeued and its calibration starts**

![Option 8: the front device is dequeued and its calibration starts](Screenshots/Console_Queue_Start_Calibration.png)

**5. Option 9: a "Failed" result is recorded (Stack push + Linked List insert)**

![Option 9: a "Failed" result is recorded (Stack push + Linked List insert)](Screenshots/Console_Record_Calibration_Result.png)

**6. Option 13: the latest result is popped and the failed device returns to the queue**

![Option 13: the latest result is popped and the failed device returns to the queue](Screenshots/Console_Stack_Pop_Failed_Return.png)

**7. Option 14: device details, waiting status and calibration history**

![Option 14: device details, waiting status and calibration history](Screenshots/Console_Device_Full_Report.png)

**8. Option 12: calibration history sorted by device ID (Bubble Sort)**

![Option 12: calibration history sorted by device ID (Bubble Sort)](Screenshots/Console_Bubble_Sort_History.png)

**9. Unit tests, part 1: BST, Queue and Stack**

![Unit tests, part 1: BST, Queue and Stack](Screenshots/Tests_Part1_BST_Queue_Stack.png)

**10. Unit tests, part 2: Linked List and integration, 51 passed, 0 failed**

![Unit tests, part 2: Linked List and integration, 51 passed, 0 failed](Screenshots/Tests_Part2_LinkedList_Integration_Pass.png)

**11. Web dashboard: two devices registered and waiting in the queue**

![Web dashboard: two devices registered and waiting in the queue](Screenshots/Web_Dashboard_Main.png)

**12. Web dashboard: after a calibration result is saved**

![Web dashboard: after a calibration result is saved](Screenshots/Web_Dashboard_Results.png)

## Team collaboration contract
- Public declarations in every `.hpp` are locked. Changing a function name, parameter or return type needs agreement from all members.
- Each member implements their structure in its matching `.cpp`. The `private` section of your own header is yours to extend.
- `Device.hpp` is shared by all members; do not edit it independently.
- `main.cpp` and `server.cpp` are the integration points, maintained by Member 5 on `master`.

## Git workflow
- Pull before you start: `git pull`.
- Each member works on their own branch (`feature/*`) and merges into `master` only when it compiles and the tests pass.
- Only edit your own files.

## Known limitations
- Data lives in memory only; it is lost when the program closes.
- The BST is not self-balancing, so a sorted insertion order gives O(n) operations.
- The web server is for local use (`localhost`) only.

## Current status
- [x] Stack
- [x] Queue
- [x] Linked List, search and sort
- [x] Console integration and input validation
- [x] Local web server and Chrome dashboard
- [x] BST final implementation merged into `master`
- [x] Tests passing for all four structures
- [x] Project report
- [x] Screenshots

## Third-party libraries
- `include/httplib.h` is the third-party single-header library [cpp-httplib](https://github.com/yhirose/cpp-httplib) (MIT license), used only for the web dashboard's HTTP server. It is not used to implement any of the four data structures.
