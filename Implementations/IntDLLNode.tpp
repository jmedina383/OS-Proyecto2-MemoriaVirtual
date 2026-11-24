/**********************
	This file implements the doubly linked node
***********************/

#include "../headers/IntDLLNode.h"

/*
    IntDLLNode(): default constructor, initializes pointers to nullptr
    and info to its default value
*/
template <class T>
IntDLLNode<T>::IntDLLNode()
    : prev(nullptr), info{}, next(nullptr) {
}

/*
    IntDLLNode(): parameterized constructor, initializes the node with
    the previous pointer, the value, and the next pointer
*/
template <class T>
IntDLLNode<T>::IntDLLNode(
    IntDLLNode<T>* p, T value, IntDLLNode<T>* n)
    : prev(p), info(value), next(n) {
}

/*
    getInfo(): returns the stored data value of the node
*/
template <class T>
T IntDLLNode<T>::getInfo() const {
    return info;
}

/*
    getNext(): returns a pointer to the next node
*/
template <class T>
IntDLLNode<T>* IntDLLNode<T>::getNext() const {
    return next;
}

/*
    getPrev(): returns a pointer to the previous node
*/
template <class T>
IntDLLNode<T>* IntDLLNode<T>::getPrev() const {
    return prev;
}

/*
    setInfo(): replaces the stored data value of the node
*/
template <class T>
void IntDLLNode<T>::setInfo(T value) {
    info = value;
}

/*
    setNext(): updates the pointer to the next node
*/
template <class T>
void IntDLLNode<T>::setNext(IntDLLNode<T>* n) {
    next = n;
}

/*
    setPrev(): updates the pointer to the previous node
*/
template <class T>
void IntDLLNode<T>::setPrev(IntDLLNode<T>* p) {
    prev = p;
}
