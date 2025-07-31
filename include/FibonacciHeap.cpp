#include "../include/FibonacciHeap.h"
#include <math.h>
#include <iostream>

FibonacciHeap::FibonacciHeap(){
	min = nullptr;
	root = new LinkedList();
}

ListNode* FibonacciHeap::Insert(int key){
	ListNode* tmp = root->push_back(key);
	if (min == nullptr || tmp->getVal()->key < min->key){
		min = tmp->getVal();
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
	consolidate();
	return min->key;
}

void FibonacciHeap::consolidate(){
	int D = (int)floor(log2(root->_size())) + 1;
	ListNode** dgr = new ListNode * [D] {nullptr};
	ListNode* current = root->getHead();
	min = current->getVal();
	while (dgr[current->getVal()->degree] != current){
		if (dgr[current->getVal()->degree] == nullptr){	
			dgr[current->getVal()->degree] = current;
			current = current->getNext();
		}else{

			ListNode* conf = dgr[current->getVal()->degree];
			dgr[current->getVal()->degree] = nullptr;
			ListNode* Pnode;
			ListNode* Cnode;

			if (conf->getVal()->key < current->getVal()->key){
				Pnode = conf;
				Cnode = current;
			} else{
				Pnode = current;
				Cnode = conf;
			}
			root->cut(Cnode->getVal()); 
			Cnode->getVal()->prnt = Pnode->getVal();
			Pnode->getVal()->chld->past(Cnode);
			Pnode->getVal()->degree++;
			if (Pnode->getVal()->key < min->key){
				min = Pnode->getVal();
			}
			current = Pnode;
		}
		if (current == nullptr){
				current = root->getHead();
			}
	}
	delete[] dgr;
}

void FibonacciHeap::decreaseKey(ListNode* node, int newKey){
	if (node->getVal()->key < newKey){
		node->getVal()->key = newKey;
		return;
	}
	node->getVal()->key = newKey;
	Node* parent = node->getVal()->prnt;
	parent->mark = true;
	cut(node);
	if (newKey < min->key){
		min = node->getVal();
	}
	cascadingCut(parent);
}

void FibonacciHeap::cut(ListNode* node){
	LinkedList* list = node->getVal()->prnt->chld;
	list->cut(node->getVal());
	root->past(node);
	node->getVal()->prnt->degree--;
	node->getVal()->prnt = nullptr;
}

void FibonacciHeap::cascadingCut(Node* node){
	while(node->mark = true){
		Node* prnt = node->prnt;
		if (prnt == nullptr){
			node->mark = false;
			return;
		}
		LinkedList* list = node->prnt->chld;
		cut(list->IsNode(node));
		node->mark = false;
		prnt->mark = true;
		node = prnt;
	}
}

FibonacciHeap::~FibonacciHeap(){
	delete root;
}