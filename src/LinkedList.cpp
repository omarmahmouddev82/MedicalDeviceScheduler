// Owner: Member 3 (Linked List - calibration history records)
#include "LinkedList.hpp"
#include <iostream>
using namespace std;

CalibrationHistory::CalibrationHistory() : head(nullptr) {}

// TODO [Member 3]: free every node in the list.
CalibrationHistory::~CalibrationHistory() {
}

// TODO [Member 3]: return true if the list has no nodes.
bool CalibrationHistory::isEmpty() const {
    return true;
}

// TODO [Member 3]: append a record at the end of the list.
void CalibrationHistory::insert(const CalibrationRecord& record) {
    (void)record;
}

// TODO [Member 3]: delete the first node whose deviceId matches,
// return false if not found.
bool CalibrationHistory::removeByDeviceId(int deviceId) {
    (void)deviceId;
    return false;
}

// TODO [Member 3]: print all records (Device ID | Date | Result | Notes).
// If empty print: "Calibration history is empty."
void CalibrationHistory::displayAll() const {
}

// TODO [Member 3]: print only records matching deviceId.
// If none found print: "No history found for this device."
void CalibrationHistory::displayByDeviceId(int deviceId) const {
    (void)deviceId;
}
