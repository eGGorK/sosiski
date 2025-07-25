#pragma once

#include <iostream>
#include "LinkedList.h"

class FibonacciHeap{  

	Node* min;
	LinkedList* root;

public:
	
	FibonacciHeap();

	Node* Insert(int key);
	
	void merge(FibonacciHeap* fheap);

	int DeleteMin();

	size_t _min() const {
		return min->key;
	}

	void decreaseKey(Node* node, int newval);

	~FibonacciHeap();

};