#include <iostream>
#include "../include/LinkedList.h"
#include "../include/FibonacciHeap.h"

int main(){

    FibonacciHeap heap;
    heap.Insert(5);
    ListNode* node = heap.Insert(10);
    heap.Insert(1);
    
    FibonacciHeap heap2;
    heap2.Insert(2);
    heap2.Insert(4);
    heap2.Insert(8);
    heap.merge(&heap2);

    heap.DeleteMin();

    heap.decreaseKey(node, 1);
/*
   LinkedList list1;
    ListNode* node = list1.push_back(1);
    list1.push_front(11);
    list1.push_back(111);
    list1.push_front(1111);
    list1.push_back(11111);
    list1.push_front(111111);
    list1.pop_back();
    list1.pop_front();
    
    LinkedList list2;
    ListNode* node2 = list2.push_back(2);
    list2.push_front(22);
    list2.push_back(222);
    list2.push_front(2222);
    list2.push_back(22222);
    list2.push_front(222222);
    list2.pop_back();
    list2.pop_front();
    list2.erase(node2);

    list1.merge(&list2);
*/
}