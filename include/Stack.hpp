#pragma once
#include "Device.hpp"
using namespace std;

class Stack {
private:
    struct Node {
        CalibrationRecord data;
        Node* next;
        explicit Node(const CalibrationRecord& value) : data(value), next(nullptr) {}
    };
    Node* topNode;
    int count;

public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool isEmpty() const;
    int size() const;
    void push(const CalibrationRecord& record);
    bool pop(CalibrationRecord& removedRecord);
    bool peek(CalibrationRecord& topRecord) const;
    void display() const;
};
