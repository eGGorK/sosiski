#include <iostream>
#include "../include/LinkedList.h"

Node* LinkedList::push_back(int key){
    Node* tmp = new Node(key);
    if (LinkedList::IsEmpty() == true){
        tail = tmp;
        head = tmp;
    }else{
        tmp->prev = tail;
        tail->next = tmp;
        tail = tmp;
    }
    size++;
    return tail;
}

Node* LinkedList::push_front(int key){
    Node* tmp = new Node(key);
    if (LinkedList::IsEmpty() == true){
        tail = tmp;
        head = tmp;
    }else{
        tmp->next = head;
        head->prev = tmp;
        head = tmp;
    }
    size++;
    return tail;
}

void LinkedList::pop_back(){
    if (LinkedList::IsEmpty() == true)
        return;
    Node* tmp = tail;
    if (tail->prev == nullptr){
        delete tmp;
        tail = nullptr;
        head = nullptr;
    }else{
        tail = tail->prev;
        delete tmp;
        tail->next = nullptr;
    }
    size--;
}
void LinkedList::pop_front(){
    if (LinkedList::IsEmpty() == true)
        return;
    Node* tmp = head;
    if (head->next == nullptr){
        delete tmp;
        head = nullptr;
        tail = nullptr;
    }else{
        head = head->next;
        delete tmp;
        head->prev = nullptr;
    }
    size--;
}

void LinkedList::erase(Node* node){
    if (node == nullptr){
        return;
    }
    if (node->next == nullptr){
        pop_back();
        return;
    }
    if (node->prev == nullptr){
        pop_front();
        return;
    }
    Node* left = node->prev;
    Node* right = node->next;
    left->next = right;
    right->prev = left;
    size--;
    delete node;
}

bool LinkedList::IsEmpty(){
    if (head == tail && head == nullptr){
        return true;
    }
    return false;
}


void LinkedList::merge(LinkedList* mlist){
/*    if (mlist->IsEmpty() == true){
        return;
    }
    tail->next = mlist->head;
    mlist->head->prev = tail;
    tail = mlist->tail;
    size+=mlist->size;
*/
     Node* current = mlist->head;
     while (current != nullptr){
        push_back(current->key);
        current = current->next;
     }
     mlist->~LinkedList();
}

LinkedList::~LinkedList(){
    while (head != nullptr){
        pop_back();
    }       
}
