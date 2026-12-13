#include <iostream>
#include <string>
#include "Device.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "LinkedList.hpp"
#include "BST.hpp"
using namespace std;

// Reads a whole line and accepts it only if it is a single integer ("12abc" is rejected).
bool readInt(const string& prompt, int& value) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) return false;
    try {
        size_t used = 0;
        value = stoi(line, &used);
        return line.find_first_not_of(" \t\r", used) == string::npos;
    } catch (...) {
        return false;  // not a number, or too big for int
    }
}

// Device IDs must be positive integers.
bool readId(const string& prompt, int& id) {
    if (readInt(prompt, id) && id > 0) return true;
    cout << "Invalid ID. Please enter a positive number.\n";
    return false;
}

// Reads a text field that is not allowed to be empty.
bool readText(const string& prompt, string& value) {
    cout << prompt;
    getline(cin, value);
    if (value.find_first_not_of(" \t\r") != string::npos) return true;
    cout << "This field cannot be empty.\n";
    return false;
}

// Checks the YYYY-MM-DD format with month 1-12 and day 1-31.
bool isValidDate(const string& date) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) return false;
    }
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

int main() {
    DeviceBST devices;
    DeviceQueue waitingQueue;
    Stack recentResults;
    CalibrationHistory history;

    int choice = -1;
    do {
        cout << "\n=== Medical Device Calibration Scheduler ===\n"
             << "1. Register device (BST - Insert)\n"
             << "2. Search device by ID (BST - Search)\n"
             << "3. Update device details (BST - Update)\n"
             << "4. Delete device (BST - Delete)\n"
             << "5. Display all devices (BST - Traversals)\n"
             << "6. Add device to waiting queue (Queue - Enqueue)\n"
             << "7. View waiting queue (Queue - Display)\n"
             << "8. Start next calibration (Queue - Dequeue)\n"
             << "9. Record calibration result (Stack + Linked List)\n"
             << "10. View recent results (Stack - LIFO)\n"
             << "11. Manage calibration history (Linked List)\n"
             << "12. Sort calibration history (Sorting - R6)\n"
             << "13. Review latest result, failed devices return to the queue (Stack - Pop)\n"
             << "14. Device full report (BST + Queue + Linked List)\n"
             << "0. Exit\n";

        if (!readInt("Choice: ", choice)) {
            if (!cin) break;  // end of input (Ctrl+Z): leave instead of looping forever
            cout << "Invalid input. Please enter a number.\n";
            choice = -1;
            continue;
        }

        if (choice == 1) {
            Device d;
            if (!readId("Enter Device ID: ", d.id)) continue;
            if (!readText("Enter Device Name: ", d.name)) continue;
            if (!readText("Enter Department: ", d.department)) continue;

            if (devices.insert(d)) {
                cout << "Device registered successfully.\n";
            } else {
                cout << "Error: Device ID already exists.\n";
            }
        } 
        else if (choice == 2) {
            int id;
            if (!readId("Enter Device ID to search: ", id)) continue;
            Device found;
            if (devices.search(id, found)) {
                cout << "Found -> ID: " << found.id << " | Name: " << found.name << " | Dept: " << found.department << "\n";
            } else {
                cout << "Device not found.\n";
            }
        } 
        else if (choice == 3) {
            int id;
            if (!readId("Enter Device ID to update: ", id)) continue;
            // The queue keeps its own copy of the device, so editing it now would leave old data there.
            if (waitingQueue.contains(id)) {
                cout << "Device is in the waiting queue. Start its calibration before updating it.\n";
                continue;
            }
            string newName, newDept;
            if (!readText("Enter new Device Name: ", newName)) continue;
            if (!readText("Enter new Department: ", newDept)) continue;

            if (devices.update(id, newName, newDept)) {
                cout << "Device updated successfully.\n";
            } else {
                cout << "Device not found.\n";
            }
        }
        else if (choice == 4) {
            int id;
            if (!readId("Enter Device ID to delete: ", id)) continue;
            if (waitingQueue.contains(id)) {
                cout << "Device is in the waiting queue. Start its calibration before deleting it.\n";
            } else if (devices.remove(id)) {
                cout << "Device deleted successfully.\n";
            } else {
                cout << "Device not found.\n";
            }
        }
        else if (choice == 5) {
            if (devices.isEmpty()) {
                cout << "No devices registered.\n";
            } else {
                cout << "Registered devices: " << devices.size() << "\n";
                cout << "--- InOrder Traversal (Sorted by ID) ---\n";
                devices.displayInOrder();
                cout << "--- PreOrder Traversal ---\n";
                devices.displayPreOrder();
            }
        }
        else if (choice == 6) {
            int id;
            if (!readId("Enter Device ID to add to waiting queue: ", id)) continue;
            Device found;
            if (!devices.search(id, found)) {
                cout << "Device must be registered in BST first.\n";
            } else if (waitingQueue.contains(id)) {
                cout << "Device is already in the waiting queue.\n";
            } else {
                waitingQueue.enqueue(found);
            }
        } 
        else if (choice == 7) {
            cout << "Waiting Queue Size: " << waitingQueue.size() << "\n";
            waitingQueue.display();
        } 
        else if (choice == 8) {
            Device nextDevice;
            if (waitingQueue.dequeue(nextDevice)) {
                cout << "Started calibration for -> ID: " << nextDevice.id << " (" << nextDevice.name << ")\n";
            } else {
                cout << "No devices are waiting.\n";
            }
        } 
        else if (choice == 9) {
            CalibrationRecord rec;
            if (!readId("Enter Device ID: ", rec.deviceId)) continue;
            Device found;
            if (!devices.search(rec.deviceId, found)) {
                cout << "Device ID not found in BST.\n";
                continue;
            }
            if (!readText("Enter Date (YYYY-MM-DD): ", rec.date)) continue;
            if (!isValidDate(rec.date)) {
                cout << "Invalid date. Use the format YYYY-MM-DD.\n";
                continue;
            }
            int resultChoice;
            if (!readInt("Enter Result (1 = Passed, 2 = Failed): ", resultChoice)
                || (resultChoice != 1 && resultChoice != 2)) {
                cout << "Invalid result. Please enter 1 or 2.\n";
                continue;
            }
            rec.result = (resultChoice == 1) ? "Passed" : "Failed";
            cout << "Enter Notes: ";
            getline(cin, rec.notes);

            recentResults.push(rec);
            history.insert(rec);
            cout << "Calibration result recorded.\n";
        } 
        else if (choice == 10) {
            cout << "Recent Results Count: " << recentResults.size() << "\n";
            recentResults.display();
        } 
        else if (choice == 11) {
            int subChoice;
            cout << "History records: " << history.size() << "\n";
            if (!readInt("1. Display All | 2. Search by Device ID | 3. Delete by Device ID: ", subChoice)) {
                cout << "Invalid input.\n";
                continue;
            }
            if (subChoice == 1) {
                history.displayAll();
            } else if (subChoice == 2) {
                int id;
                if (!readId("Enter Device ID: ", id)) continue;
                CalibrationRecord foundRec;
                if (history.searchByDeviceId(id, foundRec)) {
                    cout << "Record -> Device ID: " << foundRec.deviceId
                         << " | Date: " << foundRec.date
                         << " | Result: " << foundRec.result
                         << " | Notes: " << foundRec.notes << "\n";
                } else {
                    cout << "No calibration record found for this ID.\n";
                }
            } else if (subChoice == 3) {
                int id;
                if (!readId("Enter Device ID to delete: ", id)) continue;
                if (history.removeByDeviceId(id)) {
                    cout << "Record deleted successfully.\n";
                } else {
                    cout << "Record not found.\n";
                }
            } else {
                cout << "Unknown option. Please choose 1, 2 or 3.\n";
            }
        }
        else if (choice == 12) {
            history.sortByDeviceId();
            cout << "Calibration history sorted by Device ID.\n";
            history.displayAll();
        }
        else if (choice == 13) {
            CalibrationRecord latest;
            if (!recentResults.peek(latest)) {
                cout << "No calibration results to review.\n";
                continue;
            }
            cout << "Reviewing -> Device ID: " << latest.deviceId << " | Date: " << latest.date
                 << " | Result: " << latest.result << " | Notes: " << latest.notes << "\n";

            Device device;
            if (latest.result == "Passed") {
                cout << "Device passed. No further action needed.\n";
            } else if (!devices.search(latest.deviceId, device)) {
                cout << "Device failed, but it is no longer registered.\n";
            } else if (waitingQueue.contains(latest.deviceId)) {
                cout << "Device failed and is already waiting for recalibration.\n";
            } else if (waitingQueue.isFull()) {
                cout << "Waiting queue is full. The result stays on the stack, try again later.\n";
                continue;
            } else {
                cout << "Device failed. Sending it back to the waiting queue.\n";
                waitingQueue.enqueue(device);
            }
            recentResults.pop(latest);
            cout << "Results left to review: " << recentResults.size() << "\n";
        }
        else if (choice == 14) {
            int id;
            if (!readId("Enter Device ID for the report: ", id)) continue;
            Device device;
            if (!devices.search(id, device)) {
                cout << "Device not found.\n";
                continue;
            }
            cout << "--- Device Report ---\n"
                 << "ID: " << device.id << " | Name: " << device.name << " | Dept: " << device.department << "\n"
                 << "Waiting for calibration: " << (waitingQueue.contains(id) ? "Yes" : "No") << "\n"
                 << "Calibration history:\n";
            history.displayByDeviceId(id);
        }
        else if (choice != 0) {
            cout << "Unknown option. Please choose between 0 and 14.\n";
        }
    } while (choice != 0);

    cout << "Goodbye.\n";
    return 0;
}