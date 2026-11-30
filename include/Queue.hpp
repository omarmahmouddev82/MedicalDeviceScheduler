#pragma once
#include "Device.hpp"
using namespace std;

class DeviceQueue {
private:
    struct Node {
        Device data;
        Node* next;
        explicit Node(const Device& value) : data(value), next(nullptr) {}
    };
    Node* frontNode;
    Node* rearNode;

public:
    DeviceQueue();
    ~DeviceQueue();
    DeviceQueue(const DeviceQueue&) = delete;
    DeviceQueue& operator=(const DeviceQueue&) = delete;

    bool isEmpty() const;
    void enqueue(const Device& device);
    bool dequeue(Device& removedDevice);
    bool front(Device& nextDevice) const;
    void display() const;
};
