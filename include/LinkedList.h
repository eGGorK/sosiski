#pragma once
#include <iostream>

class LinkedList;

struct Node{
	int key;
    Node* next;
    Node* prev;
    Node* prnt;
	LinkedList* chld;
	bool mark;
    size_t degree;
    Node(int k): key(k), next(nullptr), prev(nullptr), prnt(nullptr), chld(nullptr), mark(false), degree(0) {}
};

class LinkedList{
private:

    Node* head;
    Node* tail;
    size_t size;

public:
    LinkedList():head(nullptr), tail(nullptr), size(0){}

    Node* push_back(int val);

    Node* push_front(int val);

    void pop_back();
    
    void pop_front();

    void erase(Node* node);

    void merge (LinkedList* mlist);

    bool IsEmpty();

    size_t _size(){
        return size;
    }

    ~LinkedList();
};