
#include "Stack.hpp"
#include <iostream>

using namespace std;

Stack::Stack() {
    topNode = nullptr;
    count = 0;
}

Stack::~Stack() {
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}

bool Stack::isEmpty() const {
    return topNode == nullptr;
}

int Stack::size() const {
    return count;
}

void Stack::push(const CalibrationRecord& record) {
    Node* newNode = new Node(record);

    newNode->next = topNode;
    topNode = newNode;

    count++;
}

bool Stack::pop(CalibrationRecord& removedRecord) {
    if (isEmpty()) {
        return false;
    }

    Node* temp = topNode;

    removedRecord = topNode->data;
    topNode = topNode->next;

    delete temp;

    count--;

    return true;
}

bool Stack::peek(CalibrationRecord& topRecord) const {
    if (isEmpty()) {
        return false;
    }

    topRecord = topNode->data;

    return true;
}

void Stack::display() const {
    if (isEmpty()) {
        cout << "No calibration results yet." << endl;
        return;
    }

    Node* current = topNode;

    cout << "\nRecent Calibration Results:\n";

    while (current != nullptr) {
        cout << "Device ID: " << current->data.deviceId
             << " | Date: " << current->data.date
             << " | Result: " << current->data.result
             << endl;

        current = current->next;
    }

    cout << "Total results: " << count << endl;
}
