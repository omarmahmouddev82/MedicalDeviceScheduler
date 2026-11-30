// Owner: Member 2 (Queue - FIFO, devices waiting for calibration)
#include "Queue.hpp"
#include <iostream>
using namespace std;

DeviceQueue::DeviceQueue() : frontNode(nullptr), rearNode(nullptr) {}

// TODO [Member 2]: free every node (dequeue until empty).
DeviceQueue::~DeviceQueue() {
}

// TODO [Member 2]: return true if the queue has no elements.
bool DeviceQueue::isEmpty() const {
    return true;
}

// TODO [Member 2]: add a device at the rear. Expected: O(1)
void DeviceQueue::enqueue(const Device& device) {
    (void)device;
}

// TODO [Member 2]: remove the front device, copy it into removedDevice,
// return false if empty. Don't forget to reset rearNode when queue becomes empty.
bool DeviceQueue::dequeue(Device& removedDevice) {
    (void)removedDevice;
    return false;
}

// TODO [Member 2]: copy the front device into nextDevice WITHOUT removing it,
// return false if empty.
bool DeviceQueue::front(Device& nextDevice) const {
    (void)nextDevice;
    return false;
}

// TODO [Member 2]: print devices from front to rear (ID | name | department).
// If empty print: "Waiting queue is empty."
void DeviceQueue::display() const {
}
