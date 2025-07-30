#include <iostream>
#include "../include/LinkedList.h"

Node::Node(int k){
    key = k;
    chld = new LinkedList();
    prnt = nullptr;
    mark = false;
    degree = 0;
}

Node::~Node(){
    delete chld;
}

ListNode* LinkedList::push_back(int key){
    ListNode* tmp = new ListNode(key);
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

ListNode* LinkedList::push_front(int key){
    ListNode* tmp = new ListNode(key);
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
    ListNode* tmp = tail;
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
    ListNode* tmp = head;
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
    ListNode* nodeLN = IsNode(node);
    if (nodeLN == nullptr){
        return;
    }
    if (nodeLN->getNext() == nullptr){
        pop_back();
        return;
    }
    if (nodeLN->getPrev() == nullptr){
        pop_front();
        return;
    }
    ListNode* left = nodeLN->prev;
    ListNode* right = nodeLN->next;
    left->next = right;
    right->prev = left;
    size--;
    delete nodeLN;
}

ListNode* LinkedList::cut(Node* node){
    if (node == nullptr){
        std::cerr<< "Net node - net Listnode" << std::endl;
    }
    ListNode* nodeLN = IsNode(node);
    if (nodeLN->getNext() == nullptr && nodeLN->getPrev() == nullptr){
        head = nullptr;
        tail = nullptr;
    }else if (nodeLN->getNext() == nullptr){
        nodeLN->prev->next = nullptr;
        tail = nodeLN->prev;
    }else if (nodeLN->getPrev() == nullptr){
        nodeLN->next->prev = nullptr;
        head = nodeLN->next;
    }else if (nodeLN->getNext() != nullptr && nodeLN->getPrev() != nullptr){
        ListNode* left = nodeLN->prev;
        ListNode* right = nodeLN->next;
        left->next = right;
        right->prev = left;
    }
    size--;
    nodeLN->next = nullptr;
    nodeLN->prev = nullptr;
    return nodeLN;
}

void LinkedList::past(ListNode* node){
    if (LinkedList::IsEmpty() == true){
        tail = node;
        head = node;
    }else{
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
    size++;
}

bool LinkedList::IsEmpty(){
    if (head == tail && head == nullptr){
        return true;
    }
    return false;
}

ListNode* LinkedList::IsNode(Node* node){
    ListNode* current = head;
    while (current != nullptr){
         if (current->val == node){
            return current;
        }
        current = current->next;
    }
    return nullptr;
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
     ListNode* current = mlist->head;
     while (current != nullptr){
        push_back(current->val->key);
        current = current->next;
     }
     mlist->~LinkedList();
}

LinkedList::~LinkedList(){
    while (head != nullptr){
        pop_back();
    }       
}