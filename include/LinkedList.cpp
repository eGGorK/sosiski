#include <iostream>
#include "../include/LinkedList.h"

Node* LinkedList::push_back(int key){
    Node* tmp = new Node(key);
    if (LinkedList::IsEmpty()){
        tail = tmp;
        head = tmp;
    }
    tmp->prev = tail;

    if (tail != nullptr){
       tail->next = tmp;
    }
    tail = tmp;
    return tail;
}

void LinkedList::pop(){
    if(head == nullptr){
        return;
    }
    if (size == 1){
        delete head;
        return;
    }
    Node* tmp = head;
    head = head->next;
    delete tmp;
}

bool LinkedList::IsEmpty(){
    if (head == tail && head == nullptr){
        return true;
    }
    return false;
}

LinkedList::~LinkedList(){
    if (head == nullptr)
        return;
    Node* current = head;
    while (current->prev !=nullptr){
        current = current->prev;
    }
    do {
        Node* tmp = current;
        current = current->next;
        delete tmp;
    }while (current != nullptr);
}
