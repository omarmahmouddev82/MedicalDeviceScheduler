#include <iostream>
#include <limits>
#include <string>
#include "Device.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "LinkedList.hpp"
#include "BST.hpp"
using namespace std;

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
             << "0. Exit\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            choice = -1;
            continue;
        }

        if (choice == 1) {
            Device d;
            cout << "Enter Device ID: ";
            if (!(cin >> d.id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter Device Name: ";
            getline(cin, d.name);
            cout << "Enter Department: ";
            getline(cin, d.department);

            if (devices.insert(d)) {
                cout << "Device registered successfully.\n";
            } else {
                cout << "Error: Device ID already exists.\n";
            }
        } 
        else if (choice == 2) {
            int id;
            cout << "Enter Device ID to search: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }
            Device found;
            if (devices.search(id, found)) {
                cout << "Found -> ID: " << found.id << " | Name: " << found.name << " | Dept: " << found.department << "\n";
            } else {
                cout << "Device not found.\n";
            }
        } 
        else if (choice == 3) {
            int id;
            cout << "Enter Device ID to update: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string newName, newDept;
            cout << "Enter new Device Name: ";
            getline(cin, newName);
            cout << "Enter new Department: ";
            getline(cin, newDept);

            if (devices.update(id, newName, newDept)) {
                cout << "Device updated successfully.\n";
            } else {
                cout << "Device not found.\n";
            }
        }
        else if (choice == 4) {
            int id;
            cout << "Enter Device ID to delete: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }
            if (devices.remove(id)) {
                cout << "Device deleted successfully.\n";
            } else {
                cout << "Device not found.\n";
            }
        }
        else if (choice == 5) {
            if (devices.isEmpty()) {
                cout << "No devices registered.\n";
            } else {
                cout << "--- InOrder Traversal (Sorted by ID) ---\n";
                devices.displayInOrder();
                cout << "--- PreOrder Traversal ---\n";
                devices.displayPreOrder();
            }
        }
        else if (choice == 6) {
            int id;
            cout << "Enter Device ID to add to waiting queue: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }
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
            cout << "Enter Device ID: ";
            if (!(cin >> rec.deviceId)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
                continue;
            }
            Device found;
            if (!devices.search(rec.deviceId, found)) {
                cout << "Device ID not found in BST.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter Date (e.g., 2026-12-12): ";
            getline(cin, rec.date);
            cout << "Enter Result (Passed/Failed): ";
            getline(cin, rec.result);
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
            cout << "1. Display All | 2. Search by Device ID | 3. Delete by Device ID: ";
            if (!(cin >> subChoice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }
            if (subChoice == 1) {
                history.displayAll();
            } else if (subChoice == 2) {
                int id;
                cout << "Enter Device ID: ";
                if (!(cin >> id)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid ID.\n";
                    continue;
                }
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
                cout << "Enter Device ID to delete: ";
                if (!(cin >> id)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid ID.\n";
                    continue;
                }
                if (history.removeByDeviceId(id)) {
                    cout << "Record deleted successfully.\n";
                } else {
                    cout << "Record not found.\n";
                }
            }
        }
        else if (choice == 12) {
            history.sortByDeviceId();
            cout << "Calibration history sorted by Device ID.\n";
            history.displayAll();
        }
        else if (choice != 0) {
            cout << "Unknown option. Please choose between 0 and 12.\n";
        }
    } while (choice != 0);

    cout << "Goodbye.\n";
    return 0;
}