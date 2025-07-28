#pragma once
#include <iostream>

class LinkedList;


struct Node{
	int key;
    Node* prnt;
	LinkedList* chld;
	bool mark;
    size_t degree;
    Node(int k): key(k), prnt(nullptr), chld(nullptr), mark(false), degree(0) {}
};

class ListNode{
private:
    ListNode* next;
    ListNode* prev;
    Node* val;
public:
    ListNode(int val){
        Node* node = new Node(val);
        this->val  = node;
        next = nullptr;
        prev = nullptr;
    }
    ListNode* getNext();
    ListNode* getPrev();
    ~ListNode(){ delete val; }
    friend class LinkedList;
};

class LinkedList{
private:

    ListNode* head;
    ListNode* tail;
    size_t size;

public:
    LinkedList():head(nullptr), tail(nullptr), size(0){}

    ListNode* push_back(int val);

    ListNode* push_front(int val);

    void pop_back();
    
    void pop_front();

    void erase(ListNode* node);

    void merge (LinkedList* mlist);

    bool IsEmpty();

    size_t _size(){
        return size;
    }

    ~LinkedList();
};