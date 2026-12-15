// httplib.h needs the Windows 10 API; some MinGW builds target an older version by default.
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#define WIN32_LEAN_AND_MEAN
#include "httplib.h"
#include <fstream>
#include <sstream>
#include <string>
#include "Device.hpp"
#include "BST.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "LinkedList.hpp"

using namespace std;

string readFile(const string& path) {
    ifstream file(path);
    if (!file.is_open()) return "";
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Finds a dashboard file whether the server is started from the project root or from src/ or build/.
string readWebFile(const string& name) {
    string content = readFile("web/" + name);
    if (content.empty()) content = readFile("../web/" + name);
    return content;
}

string escapeJson(const string& s) {
    string out;
    for (char c : s) {
        if (c == '"') out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return out;
}

// Reads a positive integer "id" parameter. On failure it sends a JSON error and returns false.
bool readId(const httplib::Request& req, httplib::Response& res, int& id) {
    string text = req.get_param_value("id");
    try {
        size_t used = 0;
        id = stoi(text, &used);
        if (used == text.length() && id > 0) return true;
    } catch (...) {
        // not a number, or too big for int
    }
    res.set_content("{\"ok\":false,\"msg\":\"Invalid Device ID.\"}", "application/json");
    return false;
}

int main() {
    DeviceBST devices;
    DeviceQueue waitingQueue;
    Stack recentResults;
    CalibrationHistory history;

    httplib::Server svr;

    // 1. تقديم ملفات HTML و CSS
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        string html = readWebFile("index.html");
        if (html.empty()) {
            res.status = 404;
            res.set_content("index.html not found", "text/plain");
            return;
        }
        res.set_content(html, "text/html; charset=utf-8");
    });

    svr.Get("/style.css", [](const httplib::Request&, httplib::Response& res) {
        string css = readWebFile("style.css");
        res.set_content(css, "text/css; charset=utf-8");
    });

    // 2. حالة النظام والإحصائيات
    svr.Get("/api/status", [&](const httplib::Request&, httplib::Response& res) {
        Device nextDev;
        bool hasNext = waitingQueue.front(nextDev);
        CalibrationRecord topRec;
        bool hasTop = recentResults.peek(topRec);

        string json = "{";
        json += "\"bstSize\":" + to_string(devices.size()) + ",";
        json += "\"queueSize\":" + to_string(waitingQueue.size()) + ",";
        json += "\"stackSize\":" + to_string(recentResults.size()) + ",";
        json += "\"historySize\":" + to_string(history.size()) + ",";
        json += "\"nextDevice\":\"" + (hasNext ? to_string(nextDev.id) + " - " + escapeJson(nextDev.name) : "None") + "\",";
        json += "\"latestResult\":\"" + (hasTop ? "ID " + to_string(topRec.deviceId) + " (" + escapeJson(topRec.result) + ")" : "None") + "\"";
        json += "}";
        res.set_content(json, "application/json");
    });

    // 3. تسجيل جهاز في BST
    svr.Post("/api/device/add", [&](const httplib::Request& req, httplib::Response& res) {
        if (!req.has_param("id") || !req.has_param("name") || !req.has_param("dept")) {
            res.set_content("{\"ok\":false,\"msg\":\"Missing fields\"}", "application/json");
            return;
        }
        Device d;
        if (!readId(req, res, d.id)) return;
        d.name = req.get_param_value("name");
        d.department = req.get_param_value("dept");

        if (devices.insert(d)) {
            res.set_content("{\"ok\":true,\"msg\":\"Device registered in BST successfully.\"}", "application/json");
        } else {
            res.set_content("{\"ok\":false,\"msg\":\"Device ID already exists.\"}", "application/json");
        }
    });

    // 4. البحث في BST
    svr.Get("/api/device/search", [&](const httplib::Request& req, httplib::Response& res) {
        if (!req.has_param("id")) {
            res.set_content("{\"ok\":false,\"msg\":\"Enter Device ID\"}", "application/json");
            return;
        }
        int id;
        if (!readId(req, res, id)) return;
        Device found;
        if (devices.search(id, found)) {
            string msg = "Found: " + found.name + " (" + found.department + ")";
            res.set_content("{\"ok\":true,\"msg\":\"" + escapeJson(msg) + "\"}", "application/json");
        } else {
            res.set_content("{\"ok\":false,\"msg\":\"Device not found in BST.\"}", "application/json");
        }
    });

    // 5. حذف جهاز من BST
    svr.Post("/api/device/delete", [&](const httplib::Request& req, httplib::Response& res) {
        int id;
        if (!readId(req, res, id)) return;
        if (waitingQueue.contains(id)) {
            res.set_content("{\"ok\":false,\"msg\":\"Device is in the waiting queue. Start its calibration first.\"}", "application/json");
        } else if (devices.remove(id)) {
            res.set_content("{\"ok\":true,\"msg\":\"Device deleted from BST.\"}", "application/json");
        } else {
            res.set_content("{\"ok\":false,\"msg\":\"Device not found.\"}", "application/json");
        }
    });

    // 6. إضافة جهاز لطابور المعايرة (Queue - Enqueue)
    svr.Post("/api/queue/enqueue", [&](const httplib::Request& req, httplib::Response& res) {
        int id;
        if (!readId(req, res, id)) return;
        Device found;
        if (!devices.search(id, found)) {
            res.set_content("{\"ok\":false,\"msg\":\"Device must be registered in BST first.\"}", "application/json");
        } else if (waitingQueue.contains(id)) {
            res.set_content("{\"ok\":false,\"msg\":\"Device is already in the waiting queue.\"}", "application/json");
        } else if (waitingQueue.isFull()) {
            res.set_content("{\"ok\":false,\"msg\":\"Waiting queue is full.\"}", "application/json");
        } else {
            waitingQueue.enqueue(found);
            res.set_content("{\"ok\":true,\"msg\":\"Device added to calibration queue.\"}", "application/json");
        }
    });

    // 7. بدء معايرة الجهاز التالي (Queue - Dequeue)
    svr.Post("/api/queue/dequeue", [&](const httplib::Request&, httplib::Response& res) {
        Device nextDev;
        if (waitingQueue.dequeue(nextDev)) {
            string msg = "Started calibration for ID " + to_string(nextDev.id) + " (" + nextDev.name + ")";
            res.set_content("{\"ok\":true,\"msg\":\"" + escapeJson(msg) + "\"}", "application/json");
        } else {
            res.set_content("{\"ok\":false,\"msg\":\"Waiting queue is empty.\"}", "application/json");
        }
    });

    // 8. تسجيل نتيجة المعايرة (Stack Push + LinkedList Insert)
    svr.Post("/api/calibration/record", [&](const httplib::Request& req, httplib::Response& res) {
        CalibrationRecord rec;
        if (!readId(req, res, rec.deviceId)) return;
        Device found;
        if (!devices.search(rec.deviceId, found)) {
            res.set_content("{\"ok\":false,\"msg\":\"Device ID not found in BST.\"}", "application/json");
            return;
        }
        rec.date = req.get_param_value("date");
        rec.result = req.get_param_value("result");
        rec.notes = req.get_param_value("notes");

        recentResults.push(rec);
        history.insert(rec);
        res.set_content("{\"ok\":true,\"msg\":\"Recorded in Stack (LIFO) & Calibration History.\"}", "application/json");
    });

    // 9. ترتيب السجلات (Linked List Sort - R6)
    svr.Post("/api/history/sort", [&](const httplib::Request&, httplib::Response& res) {
        history.sortByDeviceId();
        res.set_content("{\"ok\":true,\"msg\":\"Calibration history sorted by Device ID.\"}", "application/json");
    });

    cout << "Server running at http://localhost:8080\n";
    cout << "Open Google Chrome and go to: http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}