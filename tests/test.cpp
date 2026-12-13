#include <iostream>
#include <sstream>
#include <string>
#include "BST.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "LinkedList.hpp"
using namespace std;

int passed = 0;
int failed = 0;

void check(const string& name, bool ok) {
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (ok) passed++;
    else failed++;
}

// While this object exists, everything printed to cout is stored here instead of the screen.
// It is used to test the display functions and to hide the messages printed by the queue.
class CaptureOutput {
private:
    ostringstream buffer;
    streambuf* original;

public:
    CaptureOutput() : original(cout.rdbuf(buffer.rdbuf())) {}
    ~CaptureOutput() { cout.rdbuf(original); }
    string text() const { return buffer.str(); }
};

Device makeDevice(int id) {
    return {id, "Device" + to_string(id), "Dept" + to_string(id)};
}

CalibrationRecord makeRecord(int id, const string& result, const string& notes) {
    return {id, "2026-12-13", result, notes};
}

// Returns the IDs in the order they were printed, e.g. "20 30 50 ".
string extractIds(const string& output, const string& label) {
    string ids;
    size_t pos = output.find(label);
    while (pos != string::npos) {
        pos += label.length();
        ids += to_string(stoi(output.substr(pos))) + " ";
        pos = output.find(label, pos);
    }
    return ids;
}

string inOrderIds(const DeviceBST& tree) {
    CaptureOutput out;
    tree.displayInOrder();
    return extractIds(out.text(), "ID:");
}

string preOrderIds(const DeviceBST& tree) {
    CaptureOutput out;
    tree.displayPreOrder();
    return extractIds(out.text(), "ID:");
}

string historyIds(const CalibrationHistory& history) {
    CaptureOutput out;
    history.displayAll();
    return extractIds(out.text(), "Device ID ");
}

void testBST() {
    cout << "\n--- DeviceBST ---\n";
    DeviceBST tree;
    Device d;

    check("BST-01 new tree is empty with size 0", tree.isEmpty() && tree.size() == 0);
    check("BST-02 search, update and remove on empty tree return false",
          !tree.search(1, d) && !tree.update(1, "x", "y") && !tree.remove(1));

    tree.insert(makeDevice(50));
    check("BST-03 root-only tree: remove root makes it empty",
          tree.remove(50) && tree.isEmpty() && tree.size() == 0);

    int ids[] = {50, 30, 70, 20, 40, 60, 80};
    bool allInserted = true;
    for (int id : ids) allInserted = tree.insert(makeDevice(id)) && allInserted;
    check("BST-04 insert 7 devices", allInserted && tree.size() == 7);
    check("BST-05 search finds the correct device",
          tree.search(60, d) && d.id == 60 && d.name == "Device60" && d.department == "Dept60");
    check("BST-06 search for a missing ID returns false", !tree.search(999, d));
    check("BST-07 duplicate ID is rejected and old data is kept",
          !tree.insert({50, "Other", "Other"}) && tree.size() == 7
          && tree.search(50, d) && d.name == "Device50");
    check("BST-08 in-order traversal is sorted", inOrderIds(tree) == "20 30 40 50 60 70 80 ");
    check("BST-09 pre-order traversal starts from the root", preOrderIds(tree) == "50 30 20 40 70 60 80 ");
    check("BST-10 update changes name and department only",
          tree.update(40, "ECG", "ICU") && tree.search(40, d)
          && d.id == 40 && d.name == "ECG" && d.department == "ICU" && tree.size() == 7);
    check("BST-11 update a missing ID returns false", !tree.update(999, "x", "y"));

    check("BST-12 remove a leaf", tree.remove(20) && inOrderIds(tree) == "30 40 50 60 70 80 ");
    check("BST-13 remove a node with one child", tree.remove(30) && preOrderIds(tree) == "50 40 70 60 80 ");
    check("BST-14 remove the root with two children",
          tree.remove(50) && preOrderIds(tree) == "60 40 70 80 " && tree.size() == 4);
    check("BST-15 remove a missing ID keeps the size", !tree.remove(50) && tree.size() == 4);

    DeviceBST sortedTree;
    for (int id = 1; id <= 500; id++) sortedTree.insert(makeDevice(id));
    check("BST-16 sorted insertion (worst case, height n) still works",
          sortedTree.size() == 500 && sortedTree.search(500, d) && d.id == 500);
}

void testQueue() {
    cout << "\n--- DeviceQueue ---\n";
    DeviceQueue queue;
    Device d;
    bool ok;

    check("QUE-01 new queue is empty with size 0", queue.isEmpty() && !queue.isFull() && queue.size() == 0);
    {
        CaptureOutput hide;
        ok = !queue.dequeue(d) && !queue.front(d) && !queue.contains(1);
    }
    check("QUE-02 dequeue, front and contains on empty queue return false", ok);

    {
        CaptureOutput hide;
        queue.enqueue(makeDevice(7));
        ok = queue.size() == 1 && queue.dequeue(d) && d.id == 7 && queue.isEmpty();
    }
    check("QUE-03 single item: enqueue then dequeue makes it empty again", ok);

    {
        CaptureOutput hide;
        for (int id = 1; id <= 3; id++) queue.enqueue(makeDevice(id));
        ok = queue.front(d) && d.id == 1 && queue.size() == 3;
    }
    check("QUE-04 front returns the first device without removing it", ok);
    check("QUE-05 contains finds a waiting device only", queue.contains(2) && !queue.contains(99));

    string order;
    {
        CaptureOutput hide;
        while (!queue.isEmpty()) {
            queue.dequeue(d);
            order += to_string(d.id) + " ";
        }
    }
    check("QUE-06 devices leave in FIFO order", order == "1 2 3 ");

    {
        CaptureOutput hide;
        for (int id = 1; id <= maxDevices; id++) queue.enqueue(makeDevice(id));
    }
    check("QUE-07 queue is full at maximum capacity (100)", queue.isFull() && queue.size() == maxDevices);
    {
        CaptureOutput hide;
        queue.enqueue(makeDevice(101));
        ok = queue.size() == maxDevices && !queue.contains(101);
    }
    check("QUE-08 enqueue on a full queue is rejected", ok);

    {
        CaptureOutput hide;
        for (int i = 0; i < 10; i++) queue.dequeue(d);
        for (int id = 101; id <= 110; id++) queue.enqueue(makeDevice(id));
    }
    check("QUE-09 circular wrap-around reuses the freed places",
          queue.isFull() && queue.size() == maxDevices && queue.contains(110) && !queue.contains(10));

    ok = true;
    {
        CaptureOutput hide;
        for (int id = 11; id <= 110; id++) ok = queue.dequeue(d) && d.id == id && ok;
    }
    check("QUE-10 FIFO order is kept after wrap-around", ok && queue.isEmpty());
}

void testStack() {
    cout << "\n--- Stack ---\n";
    Stack stack;
    CalibrationRecord r;

    check("STK-01 new stack is empty with size 0", stack.isEmpty() && stack.size() == 0);
    check("STK-02 pop and peek on empty stack return false", !stack.pop(r) && !stack.peek(r));

    stack.push(makeRecord(1, "Passed", "only"));
    check("STK-03 single item: push then pop makes it empty again",
          stack.size() == 1 && stack.pop(r) && r.deviceId == 1 && stack.isEmpty());

    for (int id = 1; id <= 3; id++) stack.push(makeRecord(id, "Passed", "n" + to_string(id)));
    check("STK-04 peek returns the latest result without removing it",
          stack.peek(r) && r.deviceId == 3 && stack.size() == 3);

    string shown;
    {
        CaptureOutput out;
        stack.display();
        shown = out.text();
    }
    check("STK-05 display prints the latest result first", extractIds(shown, "Device ID: ") == "3 2 1 ");

    string order;
    while (stack.pop(r)) order += to_string(r.deviceId) + " ";
    check("STK-06 results leave in LIFO order", order == "3 2 1 " && stack.size() == 0);

    stack.push(makeRecord(9, "Failed", "sensor error"));
    check("STK-07 stack works again after being emptied, all fields are kept",
          stack.peek(r) && r.deviceId == 9 && r.date == "2026-12-13"
          && r.result == "Failed" && r.notes == "sensor error");
}

void testHistory() {
    cout << "\n--- CalibrationHistory ---\n";
    CalibrationHistory history;
    CalibrationRecord r;

    history.sortByDeviceId();
    check("LST-01 new list is empty, sorting it is safe", history.isEmpty() && history.size() == 0);
    check("LST-02 search and remove on empty list return false",
          !history.searchByDeviceId(1, r) && !history.removeByDeviceId(1));

    history.insert(makeRecord(5, "Passed", "only"));
    history.sortByDeviceId();
    check("LST-03 single item: sort then remove makes it empty",
          historyIds(history) == "5 " && history.removeByDeviceId(5) && history.isEmpty());

    int ids[] = {40, 10, 30, 20, 50};
    for (int id : ids) history.insert(makeRecord(id, "Passed", "n" + to_string(id)));
    check("LST-04 traversal keeps the insertion order", historyIds(history) == "40 10 30 20 50 " && history.size() == 5);
    check("LST-05 linear search finds the first, middle and last record",
          history.searchByDeviceId(40, r) && r.notes == "n40"
          && history.searchByDeviceId(30, r) && r.notes == "n30"
          && history.searchByDeviceId(50, r) && r.notes == "n50");
    check("LST-06 search for a missing ID returns false", !history.searchByDeviceId(99, r));

    check("LST-07 remove the first record", history.removeByDeviceId(40) && historyIds(history) == "10 30 20 50 ");
    check("LST-08 remove a middle record", history.removeByDeviceId(30) && historyIds(history) == "10 20 50 ");
    check("LST-09 remove the last record", history.removeByDeviceId(50) && historyIds(history) == "10 20 ");
    history.insert(makeRecord(5, "Passed", "n5"));
    check("LST-10 insert still works after removing the tail", historyIds(history) == "10 20 5 " && history.size() == 3);
    check("LST-11 remove a missing ID keeps the size", !history.removeByDeviceId(99) && history.size() == 3);

    CalibrationHistory reversed;
    for (int id = 5; id >= 1; id--) reversed.insert(makeRecord(id, "Passed", "n" + to_string(id)));
    reversed.sortByDeviceId();
    check("LST-12 Bubble Sort on reversed data (worst case)",
          historyIds(reversed) == "1 2 3 4 5 " && reversed.searchByDeviceId(4, r) && r.notes == "n4");
    reversed.sortByDeviceId();
    check("LST-13 Bubble Sort on sorted data (best case) changes nothing", historyIds(reversed) == "1 2 3 4 5 ");

    CalibrationHistory repeated;
    repeated.insert(makeRecord(2, "Failed", "first"));
    repeated.insert(makeRecord(1, "Passed", "other"));
    repeated.insert(makeRecord(2, "Passed", "second"));
    repeated.sortByDeviceId();
    string shown;
    {
        CaptureOutput out;
        repeated.displayByDeviceId(2);
        shown = out.text();
    }
    check("LST-14 sort is stable: same device keeps its record order",
          historyIds(repeated) == "1 2 2 " && shown.find("first") < shown.find("second"));
    check("LST-15 display by ID shows only that device",
          extractIds(shown, "Device ID ") == "2 2 " && shown.find("other") == string::npos);
}

// One device goes through all four structures, fails, and is sent back for recalibration.
void testWorkflow() {
    cout << "\n--- Integration workflow ---\n";
    DeviceBST devices;
    DeviceQueue waiting;
    Stack recent;
    CalibrationHistory history;
    Device d;
    CalibrationRecord r;
    CaptureOutput* hide = new CaptureOutput();

    devices.insert(makeDevice(101));
    bool queued = devices.search(101, d);
    waiting.enqueue(d);
    bool started = waiting.dequeue(d) && d.id == 101 && waiting.isEmpty();

    CalibrationRecord failedResult = makeRecord(101, "Failed", "drift");
    recent.push(failedResult);
    history.insert(failedResult);

    bool reviewed = recent.pop(r) && r.result == "Failed" && devices.search(r.deviceId, d);
    waiting.enqueue(d);
    bool requeued = waiting.contains(101) && recent.isEmpty() && history.size() == 1;

    waiting.dequeue(d);
    CalibrationRecord passedResult = makeRecord(101, "Passed", "fixed");
    recent.push(passedResult);
    history.insert(passedResult);
    bool finished = recent.peek(r) && r.result == "Passed" && history.size() == 2 && waiting.isEmpty();

    delete hide;
    check("INT-01 register, queue and start calibration", queued && started);
    check("INT-02 failed result is popped and the device returns to the queue", reviewed && requeued);
    check("INT-03 recalibration passes and the history keeps both records", finished);
}

int main() {
    testBST();
    testQueue();
    testStack();
    testHistory();
    testWorkflow();

    cout << "\nTotal: " << passed + failed << " | Passed: " << passed << " | Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
