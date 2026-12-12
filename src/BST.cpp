#include "BST.hpp"
#include <iostream>
using namespace std;

DeviceBST::DeviceBST() : root(nullptr) {}

// TODO [Member 4]: call destroy(root).
DeviceBST::~DeviceBST() {
}

// TODO [Member 4]: recursive post-order delete of all nodes.
void DeviceBST::destroy(Node* current) {
    (void)current;
}

// TODO [Member 4]: recursive insert by device.id (smaller -> left, bigger -> right).
// Return the (possibly new) subtree root.
DeviceBST::Node* DeviceBST::insertNode(Node* current, const Device& device) {
    (void)current;
    (void)device;
    return nullptr;
}

// TODO [Member 4]: public insert. Return false if the ID already exists.
bool DeviceBST::insert(const Device& device) {
    (void)device;
    return false;
}

// TODO [Member 4]: recursive search by id. Return the node or nullptr.
DeviceBST::Node* DeviceBST::searchNode(Node* current, int id) const {
    (void)current;
    (void)id;
    return nullptr;
}

// TODO [Member 4]: public search. Copy the device into foundDevice, return false if not found.
bool DeviceBST::search(int id, Device& foundDevice) const {
    (void)id;
    (void)foundDevice;
    return false;
}

// TODO [Member 4]: return the leftmost node of the subtree (used by delete).
DeviceBST::Node* DeviceBST::findMin(Node* current) const {
    (void)current;
    return nullptr;
}

// TODO [Member 4]: recursive delete handling 3 cases:
// no child / one child / two children (use in-order successor).
DeviceBST::Node* DeviceBST::deleteNode(Node* current, int id) {
    (void)current;
    (void)id;
    return nullptr;
}

// TODO [Member 4]: public remove. Return false if the ID doesn't exist.
bool DeviceBST::remove(int id) {
    (void)id;
    return false;
}

// TODO [Member 4]: recursive in-order traversal printing (ID | name | department).
void DeviceBST::inorder(Node* current) const {
    (void)current;
}

// TODO [Member 4]: if tree is empty print "No devices registered.", else call inorder(root).
void DeviceBST::displayInOrder() const {
}


bool DeviceBST::isEmpty() const {
    return root == nullptr;
}

bool DeviceBST::update(int id, const string& newName, const string& newDepartment) {
    (void)id; (void)newName; (void)newDepartment;
    return false;
}

void DeviceBST::preorder(Node* current) const {
    (void)current;
}

void DeviceBST::displayPreOrder() const {
    preorder(root);
}