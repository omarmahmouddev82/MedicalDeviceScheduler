#include "LinkedList.hpp"
#include <iostream>
using namespace std;

CalibrationHistory::CalibrationHistory() : head(nullptr), tail(nullptr), count(0) {}

CalibrationHistory::~CalibrationHistory() {
    Node *current = head;
    while (current != nullptr) {
        Node *nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

bool CalibrationHistory::isEmpty() const {
    return (head == nullptr);
}

int CalibrationHistory::size() const {
    return count;
}

void CalibrationHistory::insert(const CalibrationRecord& record) {
    Node *newNode = new Node(record);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    count++;
}

bool CalibrationHistory::removeByDeviceId(int deviceId) {
    if (head == nullptr)
        return false;

    if (head->data.deviceId == deviceId) {
        Node *temp = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete temp;
        count--;
        return true;
    } else {
        Node *prev = nullptr;
        Node *temp = head;
        while (temp != nullptr && temp->data.deviceId != deviceId) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr)
            return false;

        prev->next = temp->next;
        if (temp == tail) {
            tail = prev;
        }
        delete temp;
        count--;
        return true;
    }
}

bool CalibrationHistory::searchByDeviceId(int deviceId, CalibrationRecord& foundRecord) const {
    Node *temp = head;
    while (temp != nullptr) {
        if (temp->data.deviceId == deviceId) {
            foundRecord = temp->data;
            return true;
        }
        temp = temp->next;
    }
    return false;
}

void CalibrationHistory::displayAll() const {
    if (head == nullptr) {
        cout << "Calibration history is empty. \n";
        return;
    }
    Node *temp = head;
    while (temp != nullptr) {
        cout << "Date of calibration " << temp->data.date << endl;
        cout << "Device ID " << temp->data.deviceId << endl;
        cout << "Device result " << temp->data.result << endl;
        cout << "Notes " << temp->data.notes << endl;
        cout << "================\n";
        temp = temp->next;
    }
}

void CalibrationHistory::displayByDeviceId(int deviceId) const {
    Node *temp = head;
    bool found = false;
    while (temp != nullptr) {
        if (temp->data.deviceId == deviceId) {
            cout << "Date of calibration " << temp->data.date << endl;
            cout << "Device ID " << temp->data.deviceId << endl;
            cout << "Device result " << temp->data.result << endl;
            cout << "Notes " << temp->data.notes << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found)
        cout << "No history found for this device.\n";
}

void CalibrationHistory::sortByDeviceId() {
    if (head == nullptr || head->next == nullptr) {
        return;
    }
    bool swapped;
    do {
        swapped = false;
        Node *current = head;
        while (current->next != nullptr) {
            if (current->data.deviceId > current->next->data.deviceId) {
                CalibrationRecord temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}