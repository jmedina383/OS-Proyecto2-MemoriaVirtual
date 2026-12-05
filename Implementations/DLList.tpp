/**********************
	This file implements the doubly linked list
***********************/

#include "../headers/DLList.h"

/*
    DLList(): default constructor, creates an empty list
    head and tail point to nullptr, size is 0
*/
template <typename T>
DLList<T>::DLList()
    : head(nullptr), tail(nullptr), size(0) {
}

/*
    ~DLList(): destructor, frees all nodes in the list
*/
template <typename T>
DLList<T>::~DLList() {
    clear();
}

/*
    isEmpty(): checks if the list is empty
    returns true if head is nullptr, false otherwise
*/
template <typename T>
bool DLList<T>::isEmpty() const {
    return head == nullptr;
}

/*
    getSize(): returns the current number of elements in the list
*/
template <typename T>
int DLList<T>::getSize() const {
    return size;
}

/*
    getHead(): returns a pointer to the head node for read-only access
    allows traversing the nodes to inspect their data
*/
template <typename T>
const IntDLLNode<T>* DLList<T>::getHead() const {
    return head;
}

/*
    getTail(): returns a pointer to the tail node for read-only access
    allows traversing the nodes to inspect their data
*/
template <typename T>
const IntDLLNode<T>* DLList<T>::getTail() const {
    return tail;
}

/*
    addToHead(): inserts a new node with the given value at the beginning of the list
    constructor order: previous, data, next
*/
template <typename T>
void DLList<T>::addToHead(T value) {

    IntDLLNode<T>* newNode =
        new IntDLLNode<T>(nullptr, value, head);

    if (isEmpty()) {
        tail = newNode;
    } else {
        head->setPrev(newNode);
    }

    head = newNode;
    ++size;
}

/*
    addToTail(): inserts a new node with the given value at the end of the list
*/
template <typename T>
void DLList<T>::addToTail(T value) {

    IntDLLNode<T>* newNode =
        new IntDLLNode<T>(tail, value, nullptr);

    if (isEmpty()) {
        head = newNode;
    } else {
        tail->setNext(newNode);
    }

    tail = newNode;
    ++size;
}

/*
    deleteFromHead(): removes the first node from the list
*/
template <typename T>
void DLList<T>::deleteFromHead() {

    if (isEmpty()) {
        return;
    }

    IntDLLNode<T>* oldHead = head;
    head = head->getNext();

    if (head == nullptr) {
        // The list had only a single node.
        tail = nullptr;
    } else {
        head->setPrev(nullptr);
    }

    delete oldHead;
    --size;
}

/*
    deleteFromTail(): removes the last node from the list
*/
template <typename T>
void DLList<T>::deleteFromTail() {

    if (isEmpty()) {
        return;
    }

    IntDLLNode<T>* oldTail = tail;
    tail = tail->getPrev();

    if (tail == nullptr) {
        // The list had only a single node.
        head = nullptr;
    } else {
        tail->setNext(nullptr);
    }

    delete oldTail;
    --size;
}

/*
    extractHead(): stores the data of the first node in result and deletes the node
    returns false if the list is empty, true otherwise
*/
template <typename T>
bool DLList<T>::extractHead(T& result) {

    if (isEmpty()) {
        return false;
    }

    result = head->getInfo();
    deleteFromHead();

    return true;
}

/*
    peekHead(): retrieves the first node's data without removing it
    returns false if the list is empty, true otherwise
*/
template <typename T>
bool DLList<T>::peekHead(T& result) const {

    if (isEmpty()) {
        return false;
    }

    result = head->getInfo();
    return true;
}

/*
    extractValue(): extracts the first occurrence matching value
    deletes the node and stores its data in result
    returns false if the value is not in the list
*/
template <typename T>
bool DLList<T>::extractValue(T value, T& result) {

    IntDLLNode<T>* current = head;

    // Search for the node containing the requested data.
    while (current != nullptr) {

        if (current->getInfo() == value) {
            break;
        }

        current = current->getNext();
    }

    // The data is not in the list.
    if (current == nullptr) {
        return false;
    }

    result = current->getInfo();

    IntDLLNode<T>* previous = current->getPrev();
    IntDLLNode<T>* next = current->getNext();

    // Connect the previous node with the next node.
    if (previous != nullptr) {
        previous->setNext(next);
    } else {
        // The extracted node was the head.
        head = next;
    }

    // Connect the next node with the previous node.
    if (next != nullptr) {
        next->setPrev(previous);
    } else {
        // The extracted node was the tail.
        tail = previous;
    }

    delete current;
    --size;

    return true;
}

/*
    clear(): removes all elements from the list
*/
template <typename T>
void DLList<T>::clear() {

    while (!isEmpty()) {
        deleteFromHead();
    }
}

/*
    updateTail(): replaces the data of the last node without changing its links
    returns false if the list is empty, true otherwise
*/
template <typename T>
bool DLList<T>::updateTail(T value) {

    if (isEmpty()) {
        return false;
    }

    tail->setInfo(value);
    return true;
}
