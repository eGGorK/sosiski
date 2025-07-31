#pragma once

#include <iostream>
#include "LinkedList.h"
class FibonacciHeap{  

	Node* min;
	LinkedList* root;

public:
	
	FibonacciHeap();

	ListNode* Insert(int key);
	
	void merge(FibonacciHeap* fheap);

	int DeleteMin();

	size_t _min() const {
		return min->key;
	}

	void decreaseKey(ListNode* node, int newval);

	~FibonacciHeap();

private:
	
	void consolidate();

	void cut(ListNode* node);

	void cascadingCut(Node* node);
};