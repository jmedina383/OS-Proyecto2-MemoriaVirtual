/**********************
	This class defines the doubly linked list using templates
	Each list has three attributes:
		-head: a pointer to the first node on the list
		-tail: a pointer to the last node in the list
		-size: saves the size of the list

	The simulator uses it to store the reference string,
	the memory frames, and the history of each simulation.

    @authors
	Yean G. Bobet Torres
	ID: S01539279
	Jovan Medina Canals
	ID:S01536054
***********************/

#pragma once

#include "IntDLLNode.h"

template <class T>
class DLList {

private:
    IntDLLNode<T>* head;
    IntDLLNode<T>* tail;
    int size;

public:
    // Default constructor: creates an empty list.
    DLList();

    // Destructor: deallocates every node in the list.
    ~DLList();

    // addToHead(T val): creates a new node with val as info,
    // and this new node is the new head.
    void addToHead(T val);

    // addToTail(T val): creates a new node with val as info,
    // and this new node is the new tail.
    void addToTail(T val);

    // deleteFromHead(): removes head from the list,
    // the new head is the previous head->next.
    // If the list had only one node, head and tail point to null.
    void deleteFromHead();

    // deleteFromTail(): removes tail from the list,
    // the new tail is the previous node to tail.
    // If the list had only one node, head and tail point to null.
    void deleteFromTail();

    // getHead(): allows going across the nodes to
    // query their data.
    const IntDLLNode<T>* getHead() const;

    // getTail(): allows going across the nodes to
    // query their data.
    const IntDLLNode<T>* getTail() const;

    // extractHead(): stores the information from head
    // in result and removes the node.
    // If the list is empty, returns false.
    bool extractHead(T& result);

    // extractValue(): extracts the first match for value.
    // Removes the node and retains its data in result.
    bool extractValue(T value, T& result);

    // peekHead(): accesses the first item without removing it.
    // If the list is empty, returns false.
    bool peekHead(T& result) const;

    // isEmpty(): returns true if the list is empty.
    bool isEmpty() const;

    // getSize(): returns the list size.
    int getSize() const;

    // updateTail(): replaces the value on the last node
    // without changing its links.
    bool updateTail(T value);

    // clear(): erases each node on the list one by one.
    void clear();

    // Prevent copying the list and sharing ownership of its nodes.
    DLList(const DLList&) = delete;
    DLList& operator=(const DLList&) = delete;
};

#include "../Implementations/DLList.tpp"
