#include "BST.hpp"
#include <iostream>
using namespace std;

DeviceBST::DeviceBST() : root(nullptr), count(0) {}

DeviceBST::~DeviceBST() {
    destroy(root);
}

void DeviceBST::destroy(Node* current) {
    if (current == nullptr)
        return;

    destroy(current->left);
    destroy(current->right);
    delete current;
}

DeviceBST::Node* DeviceBST::insertNode(Node* current, const Device& device) {
    if (current == nullptr)
        return new Node(device);

    if (device.id < current->data.id)
        current->left = insertNode(current->left, device);
    else
        current->right = insertNode(current->right, device);
    return current;
}

bool DeviceBST::insert(const Device& device) {
    if (searchNode(root, device.id) != nullptr)
        return false;

    root = insertNode(root, device);
    count++;
    return true;
}

DeviceBST::Node* DeviceBST::searchNode(Node* current, int id) const {
    if (current == nullptr)
        return nullptr;
    if (current->data.id == id)
        return current;
    if (id > current->data.id)
        return searchNode(current->right, id);
    else
        return searchNode(current->left, id);
}

bool DeviceBST::search(int id, Device& foundDevice) const {
    Node* target = searchNode(root, id);
    if (target == nullptr)
        return false;

    foundDevice = target->data;
    return true;
}

bool DeviceBST::update(int id, const string& newName, const string& newDepartment) {
    Node* target = searchNode(root, id);
    if (target == nullptr)
        return false;

    target->data.name = newName;
    target->data.department = newDepartment;
    return true;
}

DeviceBST::Node* DeviceBST::findMin(Node* current) const {
    while (current != nullptr && current->left != nullptr)
        current = current->left;
    return current;
}

DeviceBST::Node* DeviceBST::deleteNode(Node* current, int id) {
    if (current == nullptr)
        return current;

    if (id < current->data.id)
        current->left = deleteNode(current->left, id);
    else
        if (id > current->data.id)
            current->right = deleteNode(current->right, id);
        else {
            if (current->left == nullptr) {
                Node* temp = current->right;
                delete current;
                return temp;
            }
            else
                if (current->right == nullptr) {
                    Node* temp = current->left;
                    delete current;
                    return temp;
                }
            Node* succ = findMin(current->right);
            current->data = succ->data;
            current->right = deleteNode(current->right, succ->data.id);
        }
    return current;
}

bool DeviceBST::remove(int id) {
    if (searchNode(root, id) == nullptr)
        return false;

    root = deleteNode(root, id);
    count--;
    return true;
}

void DeviceBST::inorder(Node* current) const {
    if (!current)
        return;

    inorder(current->left);
    cout << "ID:" << current->data.id << "\t NAME:" << current->data.name << "\t dept:" << current->data.department << "\n";
    inorder(current->right);
}

void DeviceBST::displayInOrder() const {
    if (isEmpty()) {
        cout << "No devices registered.\n";
        return;
    }
    inorder(root);
}

void DeviceBST::preorder(Node* current) const {
    if (current == nullptr)
        return;
    cout << "ID:" << current->data.id << "\t NAME:" << current->data.name << "\t dept:" << current->data.department << "\n";
    preorder(current->left);
    preorder(current->right);
}

void DeviceBST::displayPreOrder() const {
    if (isEmpty()) {
        cout << "No devices registered.\n";
        return;
    }
    preorder(root);
}

bool DeviceBST::isEmpty() const {
    return root == nullptr;
}

int DeviceBST::size() const {
    return count;
}
