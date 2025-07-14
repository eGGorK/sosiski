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

    Node(int k): key(k), next(nullptr), prev(nullptr), prnt(nullptr), chld(nullptr), mark(false) {}
};

class LinkedList{
private:

    Node* head;
    Node* tail;
    size_t size;

public:
    LinkedList():head(nullptr), tail(nullptr), size(0){}

    Node* push_back(int val);

    Node* pushPos(int val);

    Node* Search(int val);

    void pop();

    bool IsEmpty();

    ~LinkedList();
};