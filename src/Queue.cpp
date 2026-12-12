#include "Queue.hpp"
#include <iostream>
using namespace std;

DeviceQueue::DeviceQueue() {
    deviceFront = -1;
    deviceRear = -1;
}

bool DeviceQueue::isEmpty() const {
    return deviceFront == -1;
}

bool DeviceQueue::isFull() const {
    return (deviceRear + 1) % maxDevices == deviceFront;
}

int DeviceQueue::size() const {
    if (isEmpty())
        return 0;
    return (deviceRear - deviceFront + maxDevices) % maxDevices + 1;
}

void DeviceQueue::enqueue(const Device& device) {
    if (isFull()) {
        cout << "Queue is full." << endl;
        return;
    }

    if (isEmpty())
        deviceFront = 0;

    deviceRear = (deviceRear + 1) % maxDevices;
    deviceQueue[deviceRear] = device;

    cout << "Device added successfully." << endl;
}

bool DeviceQueue::dequeue(Device& removedDevice) {
    if (isEmpty()) {
        cout << "Queue is empty." << endl;
        return false;
    }

    removedDevice = deviceQueue[deviceFront];
    cout << "Removed Device: "
         << removedDevice.id << " - "
         << removedDevice.name << endl;

    if (deviceFront == deviceRear) {
        deviceFront = -1;
        deviceRear = -1;
    } else {
        deviceFront = (deviceFront + 1) % maxDevices;
    }
    return true;
}

bool DeviceQueue::front(Device& nextDevice) const {
    if (isEmpty()) {
        cout << "Queue is empty." << endl;
        return false;
    }

    nextDevice = deviceQueue[deviceFront];
    return true;
}

bool DeviceQueue::contains(int deviceId) const {
    if (isEmpty())
        return false;

    int i = deviceFront;
    while (true) {
        if (deviceQueue[i].id == deviceId)
            return true;
        if (i == deviceRear)
            break;
        i = (i + 1) % maxDevices;
    }
    return false;
}

void DeviceQueue::display() const {
    if (isEmpty()) {
        cout << "No devices waiting for calibration." << endl;
        return;
    }

    int i = deviceFront;
    while (true) {
        cout << "Department: " << deviceQueue[i].department
             << " | Name: " << deviceQueue[i].name
             << " | ID: " << deviceQueue[i].id << endl;

        if (i == deviceRear)
            break;

        i = (i + 1) % maxDevices;
    }
}