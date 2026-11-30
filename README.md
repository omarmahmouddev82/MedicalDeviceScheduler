# Medical Device Calibration Scheduler

A C++17 console application for a team Data Structures project.

## Data structures
- Stack: stores recent calibration results.
- Queue: stores devices waiting for calibration.
- Linked List: stores calibration history.
- Binary Search Tree (BST): stores and searches devices by ID.

## How the system works
1. Register device -> inserted into the **BST** (lookup by ID).
2. Add to waiting queue -> device is found in the BST, then **enqueued**.
3. Start calibration -> the next device is **dequeued**.
4. Record result -> **pushed** onto the Stack and **inserted** into the Linked List.
5. View results -> the Stack shows the latest first; the Linked List shows the full history.

## Team split
| Member | Name | Branch | Files | Job |
|---|---|---|---|---|
| 1 | Mohamed | `feature/stack` | `Stack.hpp / Stack.cpp` | Stack |
| 2 | Jana | `feature/queue` | `Queue.hpp / Queue.cpp` | Queue |
| 3 | Mustafa | `feature/linkedlist` | `LinkedList.hpp / LinkedList.cpp` | Linked List |
| 4 | Malak | `feature/bst` | `BST.hpp / BST.cpp` | BST |
| 5 | Omar | `feature/main` | `main.cpp`, `Device.hpp`, `tests/` | Integration, menu, tests, owns shared files |

Find your work with: `grep -rn "TODO \[Member N\]" src/` (replace N with your number).

## How to read this project
1. Read your `.hpp` file first. It is the contract: function names, parameters and return types.
2. Open `main.cpp` to see how your functions are called.
3. Implement your `.cpp`.

## Project structure
- `include/`: shared declarations and data models.
- `src/`: implementations and application entry point.
- `tests/`: separate test entry point (not part of the app build).
- `.vscode/`: shared VS Code build task.

## Requirements
A C++17 compiler available as `g++` in the terminal.
- **Windows:** MinGW-w64.
- **macOS:** run `xcode-select --install` (provides `g++` through Apple clang).
- **Linux:** `sudo apt install g++` (or your distro's equivalent).

Optional: the Microsoft C/C++ extension in VS Code.

```bash
g++ --version
```

## Build and run

Create the `build` folder once (it is git-ignored), then build from the project root.

**Windows (PowerShell)**
```powershell
mkdir build
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Stack.cpp src/Queue.cpp src/LinkedList.cpp src/BST.cpp -o build/MedicalDeviceScheduler.exe
.\build\MedicalDeviceScheduler.exe
```

**macOS / Linux**
```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o build/MedicalDeviceScheduler
./build/MedicalDeviceScheduler
```

**VS Code (Windows):** use `Terminal > Run Build Task`. The task is named `Build MedicalDeviceScheduler`.

## Tests
`tests/test.cpp` has its own `main()`, so it is never part of the app build. Build it separately and add only the source files you want to test (never `src/main.cpp`):
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test.cpp src/Stack.cpp -o build/tests
```

## Team collaboration contract
- Public declarations in every `.hpp` are locked. Changing a function name, parameter or return type needs agreement from all members.
- Each member implements their class in its matching `.cpp`. The `private` section of your own header is yours to extend.
- `Device.hpp` is shared by all members. Coordinate changes to it; do not edit it independently.
- `main.cpp` is the integration point. Member 5 maintains it.
- Do not edit another member's files.

## Git workflow
- Each member works on their own branch (see the team table) and never commits directly to `main`.
- Changes reach `main` only through a Pull Request, reviewed by at least one other member.
- The commit and Pull Request history shows each member's contribution.

## Current status
- [ ] Stack
- [ ] Queue
- [ ] Linked List
- [ ] BST
- [ ] main.cpp (integration)
- [ ] Tests
