# Medical Device Calibration Scheduler

A C++17 console application starter for a team Data Structures project.

## Data structures
- Stack: stores recent calibration results.
- Queue: stores devices waiting for calibration.
- Linked List: stores calibration history.
- Binary Search Tree (BST): stores and searches devices by ID.

## Team split
| Member | Files | Job |
|---|---|---|
| 1 | `Stack.hpp / Stack.cpp` | Stack |
| 2 | `Queue.hpp / Queue.cpp` | Queue |
| 3 | `LinkedList.hpp / LinkedList.cpp` | Linked List |
| 4 | `BST.hpp / BST.cpp` | BST |
| 5 | `main.cpp`, `Device.hpp`, `tests/` | Integration, menu, tests, owns shared files |

Find your work with: `grep -rn "TODO \[Member N\]" src/` (replace N with your number).

## Project structure
- `include/`: shared declarations and data models.
- `src/`: implementations and application entry point.
- `tests/`: separate test entry point (not part of the app build).
- `.vscode/`: shared VS Code build task.

## Requirements
Install a C++ compiler available as `g++` in the terminal (for example, MinGW-w64 on Windows), and install the Microsoft C/C++ extension in VS Code.

```bash
g++ --version
```

## Build
Create the `build` folder once (it is git-ignored), then build from the project root:
```bash
mkdir build
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Stack.cpp src/Queue.cpp src/LinkedList.cpp src/BST.cpp -o build/MedicalDeviceScheduler.exe
```

## Run (Windows PowerShell)
```powershell
.\build\MedicalDeviceScheduler.exe
```

## VS Code
Open this folder in VS Code. Use `Terminal > Run Build Task` to build. The task is named `Build MedicalDeviceScheduler`.

## Team collaboration contract
- Do not rename shared classes, structs, public methods, or header files without agreement.
- Each member implements their assigned class in its matching `.cpp` and updates its `.hpp` only when the public interface must change.
- `Device.hpp` is shared by all members. Coordinate changes to it; do not edit it independently.
- `main.cpp` is the integration point. Member 5 maintains it.
- Use feature branches (`feature/stack`, `feature/queue`, ...) and Pull Requests. Do not commit directly to `main`.
- `tests/test.cpp` has its own `main()`; do not include it in the application build command.

## Current status
Skeleton only: every function compiles and returns a default value. Implement the `TODO` items.
