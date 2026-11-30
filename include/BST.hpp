#pragma once
#include "Device.hpp"
using namespace std;

class DeviceBST {
private:
    struct Node {
        Device data;
        Node* left;
        Node* right;
        explicit Node(const Device& value) : data(value), left(nullptr), right(nullptr) {}
    };
    Node* root;

    Node* insertNode(Node* current, const Device& device);
    Node* searchNode(Node* current, int id) const;
    Node* deleteNode(Node* current, int id);
    Node* findMin(Node* current) const;
    void inorder(Node* current) const;
    void destroy(Node* current);

public:
    DeviceBST();
    ~DeviceBST();
    DeviceBST(const DeviceBST&) = delete;
    DeviceBST& operator=(const DeviceBST&) = delete;

    bool insert(const Device& device);
    bool search(int id, Device& foundDevice) const;
    bool remove(int id);
    void displayInOrder() const;
};
