#pragma once

#include <iostream>

struct Node {
	int val;
	Node* prev;
	Node* next;
	Node* prnt; 
	Node* chld;
	int degree;
	bool mark;

	Node() {
		val = 0;
		prev = next = prnt = chld = nullptr;
		degree = 0;
		mark = false;
	}
};

class FibonacciHeap{  
	
	Node* heap;
	size_t size;
	
	void consolidate();

	void _adtoList(Node*& f, Node*& s);

	void cut(Node* node);

	void cascadingcut(Node* p);

	void deleteAll(Node* h);

	void _cutfromList(Node*& node);

public:
	
	FibonacciHeap() { heap = nullptr; size = 0;}

	Node* Insert(int val);
	
	Node* merge(FibonacciHeap* fheap);

	int DeleteMin();

	size_t _size() const {
		return size;
	}

	size_t _min() const {
		return heap->val;
	}

	void decreaseKey(Node* node, int newval);

	~FibonacciHeap();

};