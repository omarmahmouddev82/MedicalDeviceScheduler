// Owner: Member 3 (Linked List - calibration history records)
#include "LinkedList.hpp"
#include <iostream>
using namespace std;

CalibrationHistory::CalibrationHistory() : head(nullptr) {}

//Delete every node in the list.
CalibrationHistory::~CalibrationHistory() {
    Node *current = head;
    while(current != nullptr){
        Node *nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

// TODO [Member 3]: return true if the list has no nodes.
bool CalibrationHistory::isEmpty() const {
    return (head == nullptr);
}

// TODO [Member 3]: append a record at the end of the list.
void CalibrationHistory::insert(const CalibrationRecord& record) {
    Node *newNode = new Node(record);
    if(head == nullptr){
        head = newNode;
        newNode->next = NULL;
        return;
    }
    else{
        Node *temp = head;
        while(temp->next != nullptr){
            temp = temp->next;
        }
        temp->next = newNode;
        newNode = nullptr;
    }
}

// TODO [Member 3]: delete the first node whose deviceId matches,
// return false if not found.
bool CalibrationHistory::removeByDeviceId(int deviceId) {
    //Case1: Empty List
    if(head == nullptr)
        return false;
    //Case2: First Node matches
    if(head->data.deviceId == deviceId){
        Node *temp = head;
        head = head->next;
        delete temp;
        return true;
    }
    //Case3: In mid or end
    else{
        Node *prev = nullptr;
        Node *temp = head;
        while(temp != nullptr && temp->data.deviceId != deviceId){
            prev = temp;
            temp = temp->next;
        }
        if(temp == nullptr)
            return false;
        prev->next = temp->next;
        delete temp;
        return true;
    }

}

// TODO [Member 3]: print all records (Device ID | Date | Result | Notes).
// If empty print: "Calibration history is empty."
void CalibrationHistory::displayAll() const {
    if(head == nullptr){
        cout << "Calibration history is empty. \n";
        return;
    }
    Node *temp = head;
    while(temp != nullptr){
        cout << "Date of calibration " << temp->data.date << endl;
        cout << "Device ID " << temp->data.deviceId << endl;
        cout << "Device result " << temp->data.result << endl;
        cout << "Notes " << temp->data.notes << endl;
        cout << "================\n";
        temp = temp->next;
    }
}

// TODO [Member 3]: print only records matching deviceId.
// If none found print: "No history found for this device."
void CalibrationHistory::displayByDeviceId(int deviceId) const {
    Node *temp = head;
    bool found = false;
    while(temp != nullptr){
        if(temp->data.deviceId == deviceId){
            cout << "Date of calibration " << temp->data.date << endl;
            cout << "Device ID " << temp->data.deviceId << endl;
            cout << "Device result " << temp->data.result << endl;
            cout << "Notes " << temp->data.notes << endl;
            found = true;
        }
    temp = temp->next;
    }
    if(! found)
        cout << "No history found for this device.";

}
