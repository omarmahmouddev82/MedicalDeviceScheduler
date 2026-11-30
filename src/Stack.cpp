// Owner: Member 1 (Stack - LIFO, stores recent calibration results)
#include "Stack.hpp"
#include <iostream>
using namespace std;

Stack::Stack() : topNode(nullptr) {}

// TODO [Member 1]: free every node (pop until empty).
Stack::~Stack() {
}

// TODO [Member 1]: return true if the stack has no elements.
bool Stack::isEmpty() const {
    return true;
}

// TODO [Member 1]: add a new node on top of the stack. Expected: O(1)
void Stack::push(const CalibrationRecord& record) {
    (void)record;
}

// TODO [Member 1]: remove the top node, copy its data into removedRecord,
// return false if the stack is empty. Expected: O(1)
bool Stack::pop(CalibrationRecord& removedRecord) {
    (void)removedRecord;
    return false;
}

// TODO [Member 1]: copy the top data into topRecord WITHOUT removing it,
// return false if the stack is empty. Expected: O(1)
bool Stack::peek(CalibrationRecord& topRecord) const {
    (void)topRecord;
    return false;
}

// TODO [Member 1]: print records from top to bottom (Device ID, Date, Result).
// If empty print: "No calibration results yet."
void Stack::display() const {
}
