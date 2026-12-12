# Medical Device Calibration Scheduler

A C++17 Data Structures team project featuring both a **Console Application** and a **Live Web Dashboard** powered by an embedded C++ HTTP server (`cpp-httplib`).

## Data Structures & Algorithms
- **Binary Search Tree (BST):** Stores, searches, updates, deletes, and traverses (`InOrder` & `PreOrder`) registered devices by ID.
- **Circular Array Queue:** Manages devices waiting for calibration in FIFO order.
- **Stack:** Stores recent calibration results in LIFO order.
- **Singly Linked List:** Stores full calibration history with search, delete, and **Bubble Sort by Device ID (R6)**.

## How the System Works
1. **Register Device:** Inserted into the **BST** (unique lookup by ID).
2. **Add to Waiting Queue:** Validated against the BST, then **enqueued** into the Circular Array Queue.
3. **Start Calibration:** Next waiting device is **dequeued** (FIFO).
4. **Record Result:** Calibration report is **pushed** onto the Stack (LIFO) and **inserted** into the Linked List history.
5. **View & Sort History:** View latest results from the Stack, or search/delete/sort the full history in the Linked List.

## Team Split
| Member | Name | Branch | Files | Responsibility |
|---|---|---|---|---|
| 1 | Mohamed | `feature/stack` | `Stack.hpp`, `Stack.cpp` | Stack (LIFO recent results) |
| 2 | Jana | `feature/queue` | `Queue.hpp`, `Queue.cpp` | Circular Array Queue (FIFO waiting list) |
| 3 | Mustafa | `feature/linkedlist` | `LinkedList.hpp`, `LinkedList.cpp` | Linked List (history, search, delete, Bubble Sort) |
| 4 | Malak | `feature/bst` | `BST.hpp`, `BST.cpp` | Binary Search Tree (CRUD & traversals) |
| 5 | Omar | `master` | `main.cpp`, `Device.hpp`, `server.cpp`, `web/` | System integration, input validation, Web Dashboard |

## Project Structure
- `include/`: Shared data models (`Device.hpp`), header contracts (`BST.hpp`, `Queue.hpp`, `Stack.hpp`, `LinkedList.hpp`), and `httplib.h`.
- `src/`: C++ implementations, console entry point (`main.cpp`), and local HTTP server (`server.cpp`).
- `web/`: Frontend dashboard (`index.html`, `style.css`) communicating with the C++ backend via REST endpoints.
- `tests/`: Unit test entry point.

## Requirements
- A C++17 compiler (`g++`, e.g., MinGW-w64 on Windows).
- Google Chrome (or any modern browser) for the Web Dashboard mode.

## Build & Run

### Option 1: Console Application (`main.cpp`)
From the `src/` directory:
```powershell
g++ -std=c++17 main.cpp BST.cpp Queue.cpp Stack.cpp LinkedList.cpp -I../include -o main.exe
.\main.exe
