#include "../include/FibonacciHeap.h"
#include <math.h>
#include <iostream>


FibonacciHeap::FibonacciHeap(){
	min = nullptr;
	root = new LinkedList();
}

Node* FibonacciHeap::Insert(int key){
	Node* tmp = root->push_back(key);
	if (min == nullptr || tmp->key < min->key){
		min = tmp;
	}
	return tmp;
}
void FibonacciHeap::merge(FibonacciHeap* fheap){
	if (fheap->root->IsEmpty() == true){
		return;
	}	
	root->merge(fheap->root);
	if (fheap->min->key < min->key){
		min = fheap->min;
	}
	fheap = nullptr;
}

int FibonacciHeap::DeleteMin(){
	if (root->IsEmpty()){
		std::cerr<< "Sosiska" << std::endl;
	}
	if (min->chld != nullptr){
		root->merge(min->chld);	
	}
	root->erase(min);

	int D = (int)floor(log2(root->_size())) + 1;
	Node** dgr = new Node * [D] {nullptr};
	Node* current = nullptr;
	min = current;
	while (dgr[current->degree] = current){
		
		if (dgr[current->degree] == nullptr){	
			dgr[current->degree] = current;
			current = current->next;
		}else{
			Node* conf = dgr[current->degree];
			Node* Pnode;
			Node* Cnode;

			if (conf->key < current->key){
				Pnode = conf;
				Cnode = current;
			} else{
				Pnode = current;
				Cnode = conf;
			}
			root->erase(Cnode);
			Cnode = Pnode->chld->push_back(Cnode->key);
			Cnode->prnt = Pnode;
			if (Pnode->key < min->key){
				min = Pnode;
			}
		}
	}
	return min->key;
}

FibonacciHeap::~FibonacciHeap(){
	delete root;
}