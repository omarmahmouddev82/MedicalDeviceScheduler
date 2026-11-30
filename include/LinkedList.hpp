#pragma once
#include "Device.hpp"
using namespace std;

class CalibrationHistory {
private:
    struct Node {
        CalibrationRecord data;
        Node* next;
        explicit Node(const CalibrationRecord& value) : data(value), next(nullptr) {}
    };
    Node* head;

public:
    CalibrationHistory();
    ~CalibrationHistory();
    CalibrationHistory(const CalibrationHistory&) = delete;
    CalibrationHistory& operator=(const CalibrationHistory&) = delete;

    bool isEmpty() const;
    void insert(const CalibrationRecord& record);
    bool removeByDeviceId(int deviceId);
    void displayAll() const;
    void displayByDeviceId(int deviceId) const;
};
