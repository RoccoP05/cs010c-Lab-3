#include <iostream>
#include "list_doubly_linked.h"

//Constructor
template <typename T>
ListDoublyLinked<T>::ListDoublyLinked() : head(nullptr), tail(nullptr), cur_size(0){}

//Destructor
template <typename T>
ListDoublyLinked<T>::~ListDoublyLinked(){
    while(head != nullptr){
        head = std::move(head->next);
    }
    head.reset();
    tail = nullptr;
}

//Performs a deep copy of the linked list
template <typename T>
ListDoublyLinked<T>::ListDoublyLinked(const ListDoublyLinked& other){
    Node* curr = other.head.get();
    while(curr != nullptr){
        Insert(curr->item, cur_size);
        curr = curr->next.get();
    }
}

//Copy assignment
template <typename T>
ListDoublyLinked<T>& ListDoublyLinked<T>::operator=(const ListDoublyLinked& other){
    if(this == &other) return *this;
    while(head != nullptr){
        head = std::move(head->next);
    }
    tail = nullptr;
    cur_size = 0;

    Node* curr = other.head.get();
    while(curr != nullptr){
        Insert(curr->item, cur_size);
        curr = curr->next.get();
    }
    return *this;
}

//Returns size of linked list
template <typename T>
unsigned int ListDoublyLinked<T>::Size(){
    return cur_size;
}

//Return item at given position
template <typename T>
const T& ListDoublyLinked<T>::Get(const unsigned int pos){
    return GetNode(pos)->item;
}

//Return position of item or -1 if not found
template <typename T>
int ListDoublyLinked<T>::Find(const T &item){
    int i = 0;
    Node* curr = head.get();
    while(curr != nullptr){
        if(curr->item == item){
            return i;
        }
        curr = curr->next.get();
        i++;
    }
    return -1;
}

//Remove node from list
template <typename T>
void ListDoublyLinked<T>::Remove(const unsigned int pos){
    if(pos >= cur_size){
        throw std::out_of_range("Position out of range!");
    }
    //Case 1: Only node
    if(cur_size == 1){
        head.reset();
        tail = nullptr;
    }
    //Case 2: Removing first node
    else if(pos == 0){
        head = std::move(head->next);
        head->prev = nullptr;
    }
    //Removing node elsewhere
    else{
        //Case 3: Removing tail node
        if(pos == cur_size-1){
        auto prev = GetNode(pos-1);
        prev->next.reset();
        tail = prev;
        }
        //Case 4: Removing in middle
        else{
        auto target = GetNode(pos);
        auto prev = GetNode(pos-1);
        target->next->prev = prev;
        prev->next = std::move(target->next);
        }
    }
    cur_size--;
    return;
}

//Inserts given item at designated position
template <typename T>
void ListDoublyLinked<T>::Insert(const T &item, const unsigned int pos){
    if(pos > cur_size){
        throw std::out_of_range("Position out of range!");
    }
    auto n = std::unique_ptr<Node>(new Node);
    n->item = item;

    
    if(pos == 0){
        //Case 1: Only item in list
        if(cur_size == 0){
            head = std::move(n);
            tail = head.get();
        }
        //Case 2: Inserting at head
        else{
        n->prev = nullptr;
        n->next = std::move(head);
        n->next->prev = n.get();
        head = std::move(n);
        }
    }
    //Inserting elsewhere
    else{
        auto prev = GetNode(pos -1);

        //Case 3: Inserting at tail
        if(pos == cur_size){
            n->prev = tail;
            tail->next = std::move(n);
            tail = tail->next.get();
        }
        //Case 4: Inserting in middle
        else{
            n->prev = prev;
            n->next = std::move(prev->next);
            n->next->prev = n.get();
            prev->next = std::move(n);
            
        }
    }
    cur_size++;
}