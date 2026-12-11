// Owner: Member 5 (Integration - menu, input handling, connecting all structures)
#include <iostream>
#include "Device.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "LinkedList.hpp"
#include "BST.hpp"
using namespace std;

int main()
{
    DeviceBST devices;
    DeviceQueue waitingQueue;
    Stack recentResults;
    CalibrationHistory history;

    int choice = -1;
    do {
        cout << "\n=== Medical Device Calibration Scheduler ===\n"
             << "1. Register device (BST)\n"
             << "2. Search device by ID (BST)\n"
             << "3. Add device to waiting queue\n"
             << "4. View waiting queue\n"
             << "5. Start next calibration\n"
             << "6. Record calibration result\n"
             << "7. View recent results (Stack)\n"
             << "8. View calibration history (Linked List)\n"
             << "0. Exit\n"
             << "Choice: ";

        // TODO [Member 5]: read choice safely. If input is not a number:
        // clear cin, ignore the rest of the line, print "Invalid input", and continue.
        if (!(cin >> choice))
        {
            break;
        }

        if (choice == 1)
        {
            // TODO [Member 5]: read id/name/department -> devices.insert(); report success or duplicate ID.
        }
        else if (choice == 2)
        {
            // TODO [Member 5]: read id -> devices.search(); print the device or "Device not found."
        }
        else if (choice == 3)
        {
            // TODO [Member 5]: read id -> must exist in BST -> waitingQueue.enqueue().
        }
        else if (choice == 4)
        {
            // TODO [Member 5]: waitingQueue.display()
        }
        else if (choice == 5)
        {
            // TODO [Member 5]: waitingQueue.dequeue() -> print which device calibration started, or "No devices are waiting."
        }
        else if (choice == 6)
        {
            // TODO [Member 5]: read CalibrationRecord -> recentResults.push() AND history.insert().
        }
        else if (choice == 7)
        {
            // TODO [Member 5]: recentResults.display()
        }
        else if (choice == 8)
        {
            // TODO [Member 5]: history.displayAll()
        }
        else if (choice != 0)
        {
            // TODO [Member 5]: print "Unknown option."
        }
    } while (choice != 0);

    cout << "Goodbye.\n";
    return 0;
}
