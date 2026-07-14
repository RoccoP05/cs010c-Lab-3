#ifndef LIST_DOUBLY_LINKED_H_
#define LIST_DOUBLY_LINKED_H_
#include <iostream>
#include <memory>

template <typename T>
class ListDoublyLinked{
    //Use next and head as smart pointers to have ownership chain, with prev and tail as raw pointers to avoid double free during deletion
    private:
        //Extra data members like previous to have double ended traversal
        struct Node{
        T item;
        std::unique_ptr<Node> next;
        Node* prev;
        };

        std::unique_ptr<Node> head = nullptr;
        Node* tail = nullptr;
        size_t cur_size = 0;

        //Helper function to access node at a position
        Node* GetNode(unsigned int pos){
            if(pos >= cur_size){
                throw std::out_of_range("Position is out of range!");
            }
            Node* n = head.get();
            while(pos--){
                n = n->next.get();
            }
            return n;
        }

    public:
        ListDoublyLinked() = default;
        ~ListDoublyLinked() = default;
        ListDoublyLinked(const ListDoublyLinked& other);
        ListDoublyLinked& operator=(const ListDoublyLinked& other);
           
        unsigned int Size();
        const T& Get(const unsigned int pos);
        int Find(const T &item);
        void Remove(const unsigned int pos);
        void Insert(const T &item, const unsigned int pos);
};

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
        auto prev = tail->prev;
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
        //Case 3: Inserting at tail
        if(pos == cur_size){
            n->prev = tail;
            tail->next = std::move(n);
            tail = tail->next.get();
        }
        //Case 4: Inserting in middle
        else{
            auto prev = GetNode(pos - 1);
            n->prev = prev;
            n->next = std::move(prev->next);
            n->next->prev = n.get();
            prev->next = std::move(n);
        }
    }
    cur_size++;
}

template <typename T>
void List<T>::MoveToBack(size_t pos) {
    if(!pos || pos > cur_size) throw std::out_of_range("Position out of range!");
    Node* prev = GetNode(pos-1);
    Node* curr = prev->next;
    if(curr == tail){
        cout << "Node is already at back";
        return;
    }
    if(curr == head){
        head = head->next;
    }
    else{
        prev->next = curr->next;
    }
    tail->next = curr;
    tail = curr;
    curr->next = nullptr;
    return;
}

#endif

template <typename T>
void Queue<T>::MakeOddPalindrome() {
    Stack<T> temp;
    int val = Size();
    for(int i = 0; i < val; i++){
        temp.Push(Front());
        Push(Front());
        Pop();
    }
    for(int i = 0; i < val; i++){
        Push(temp.Top());
        temp.Pop();
    }
}