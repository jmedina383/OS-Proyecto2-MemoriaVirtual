/**********************
	This class defines the doubly linked node using templates
	Each node has three attributes:
		-info: stores the actual value
		-next: a pointer to the next node in the list
		-prev: a pointer to the previous node in the list

    @authors
	Yean G. Bobet Torres
	ID: S01539279
	Jovan Medina Canals
	ID:S01536054
***********************/

#pragma once

template <class T>
class IntDLLNode {

public:
    // IntDLLNode(): default constructor: creates an empty node.
    IntDLLNode();

    // IntDLLNode(): creates a node with a previous pointer,
    // data, and a next pointer.
    IntDLLNode(IntDLLNode<T>* p, T value, IntDLLNode<T>* n);

    // Accessors.
    T getInfo() const;
    IntDLLNode<T>* getNext() const;
    IntDLLNode<T>* getPrev() const;

    // Mutators.
    void setInfo(T value);
    void setNext(IntDLLNode<T>* n);
    void setPrev(IntDLLNode<T>* p);

private:
    IntDLLNode<T>* prev;
    T info;
    IntDLLNode<T>* next;
};

#include "../Implementations/IntDLLNode.tpp"
