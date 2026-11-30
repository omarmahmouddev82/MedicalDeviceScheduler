#pragma once
#include <string>
using namespace std;

struct Device {
    int id{};
    string name;
    string department;
};

struct CalibrationRecord {
    int deviceId{};
    string date;
    string result;
    string notes;
};
