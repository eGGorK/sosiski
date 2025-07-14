#pragma once

#include <iostream>
#include "LinkedList.h"

class FibonacciHeap{  
	
	LinkedList* heap;

public:
	
	FibonacciHeap() { root = nullptr;}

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