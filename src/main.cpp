#include <iostream>
#include "../include/LinkedList.h"

int main(){
    LinkedList list;
    list.push_back(5);
    list.push_back(10);
    list.push_back(1);
    std::cout <<list.IsEmpty() << std::endl;
}