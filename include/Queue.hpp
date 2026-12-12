#pragma once
#include "Device.hpp"
using namespace std;

const int maxDevices = 100;

class DeviceQueue {
private:
    Device deviceQueue[maxDevices];
    int deviceFront;
    int deviceRear;

public:
    DeviceQueue();

    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    void enqueue(const Device& device);
    bool dequeue(Device& removedDevice);
    bool front(Device& nextDevice) const;
    bool contains(int deviceId) const;
    void display() const;
};