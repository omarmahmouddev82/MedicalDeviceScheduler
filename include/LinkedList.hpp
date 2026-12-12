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
    Node* tail;
    int count;

public:
    CalibrationHistory();
    ~CalibrationHistory();
    CalibrationHistory(const CalibrationHistory&) = delete;
    CalibrationHistory& operator=(const CalibrationHistory&) = delete;

    bool isEmpty() const;
    int size() const;
    void insert(const CalibrationRecord& record);
    bool removeByDeviceId(int deviceId);
    bool searchByDeviceId(int deviceId, CalibrationRecord& foundRecord) const;
    void displayAll() const;
    void displayByDeviceId(int deviceId) const;
    void sortByDeviceId();

};
