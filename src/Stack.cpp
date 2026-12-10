#include "Stack.hpp"

#include <iostream>
H
using namespace std;

Stack::Stack(){

topNode = nullptr;

}

Stack::~Stack () {

while (topNode != nullptr){
Node* temp = topNode;
topNode = topNode->next;
delete temp;
}

}


bool Stack::isEmpty() const {
if (topNode == nullptr) {
return true;
}
else {
return false;
}

}

void Stack::push ( const CalibrationRecord& record ) {
Node*newnode = new Node (record);
newnode->next = topNode;
topNode = newnode;

}

bool Stack::pop ( CalibrationRecord& removedRecord ) {
if ( topNode == nullptr ) {
return false;

}
Node* temp = topNode;
removedRecord =topNode-> data;
topNode = topNode -> next;
delete temp;
return true;

}

bool Stack::peek (  CalibrationRecord& topRecord ) const{

if ( topNode == nullptr ) {
return false;
}
topRecord = topNode -> data;
return true;

}



void Stack::display () const {

if (topNode == nullptr ) {
cout<< "No calibration results yet." << endl;
return;
}

Node* ptr = topNode;

while ( ptr != nullptr ) {
cout<< ptr-> data.deviceId<< " | "
<< ptr-> data.date << " | "
<< ptr-> data.result << endl;
ptr= ptr-> next;
}

}
