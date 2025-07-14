#include "../include/FibonacciHeap.h"
#include <math.h>
#include <iostream>

Node* FibonacciHeap::Insert(int val){
	Node* newNode = new Node();
	newNode->val = val;
	if (size == 0) {
		heap = newNode;
		heap->next = newNode;
		heap->prev = newNode;
		size = 1;
	}
	else {
		newNode->next = newNode;
		newNode->prev = newNode;
		_adtoList(heap, newNode);
		if (newNode->val < heap->val) {
			heap = newNode;
		}
		size++;
	}
	return heap;
}

Node* FibonacciHeap::merge(FibonacciHeap* fheap) {
	if (fheap->size == 0) {
		return heap;
	}
	if (size == 0) {
		heap = fheap->heap;
		size = fheap->size;
		return heap;
	}
	size += fheap->size;
	Node* prevNode = heap->prev;
	heap->prev = fheap->heap;
	fheap->heap->next->prev = prevNode;
	if (fheap->heap->val < heap->val) {
		heap = fheap->heap;
	}
	return heap;
}

int FibonacciHeap::DeleteMin() {
    if (size == 0) {
        std::cerr << "Heap is empty" << std::endl;
        return -1;
    }
    Node* prevheap = heap;

    if (heap->chld) {
        Node* child = heap->chld;
        do {
            child->prnt = nullptr;
            child = child->next;
        } while (child != heap->chld);
        _adtoList(heap, heap->chld);
    }

    _cutfromList(heap); 
    if (heap == heap->next) {
        heap = nullptr;
    } else {
        heap = heap->next;
    }

    consolidate();
    size--;
    int min = prevheap->val;
    delete prevheap;
    return min;
}

FibonacciHeap::~FibonacciHeap() {
		if (heap != nullptr)
			deleteAll(heap);
}

void FibonacciHeap::decreaseKey(Node* node, int newval) {
		if (node->prnt->val < newval) {
			node->val = newval;
			return;
		}
		Node* parent = node->prnt;
		cut(node);
		cascadingcut(parent);
	}

void FibonacciHeap::cut(Node* node) {
	if (node->prev == node) { // нет других соседей
		node->prnt->chld = nullptr;
	}
	else {
		if (node->prnt->chld == node) {  //родитель ссылается на след. ребенка
			node->prnt->chld = node->prev;
		}
		_cutfromList(node); // вырезаем из детей
	}
	node->prnt = nullptr;

	_adtoList(heap, node); //добавляем в корневой список
}

void FibonacciHeap::deleteAll(Node* h) {
	Node* current = h;
    if (h == nullptr){
        return;
    }
	do {
		Node* tmp = current;
		current = current->next;
		deleteAll(tmp->chld);
		delete tmp;
	} while (current != h);
}

void FibonacciHeap::_adtoList(Node*& list, Node*& node) {
	if (!list)
		list = node;
	if (!node)
		return;
	Node* L = list->next; 
	Node* R = node->prev;
	node->prev = list;
	list->next = node;
	L->prev = R;
	R->next = L;
}

void FibonacciHeap::_cutfromList(Node*& node) {
	if (!node)
		return;
	Node* L = node->next; 
	Node* R = node->prev;
	L->prev = R;
	R->next = L;

}

void FibonacciHeap::consolidate() {
	
	int D = (int)floor(log2(size)) + 1;
	Node** dgr = new Node * [D] {nullptr};

	Node* current = heap;
	Node* start = heap;
	
	while (dgr[current->degree] != current) {
		if (dgr[current->degree] == nullptr) {
			dgr[current->degree] = current;
			current = current->prev;
		}
		else {
			Node* conflict = dgr[current->degree];
			dgr[current->degree] = nullptr;

			Node* Pnode;
			Node* Cnode;

			if (conflict->val < current->val) {
				Pnode = conflict;
				Cnode = current;
			}
			else {
				Pnode = current;
				Cnode = conflict;
			}
			_cutfromList(Cnode);
			Cnode->next = Cnode;
			Cnode->prev = Cnode;
			_adtoList(Pnode->chld, Cnode);

			Cnode->prnt = Pnode;
			Pnode->degree++;
			current = Pnode;

			if (heap->val > current->val)
				heap = current;
		}
	}
	delete[] dgr;
}

void FibonacciHeap::cascadingcut(Node* p) {
	while (p->mark == true) {
		cut(p);
		p = p->prnt;
	}
	p->mark = false;
}
