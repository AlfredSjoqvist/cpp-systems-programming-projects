// This file handles the functionality for the MyPriorityQueue-class.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "MyVector.h"
#include "MyException.h"


template <typename T, typename C>
class MyPriorityQueue
{


public:
    /*
     * Constructor.
     */
    MyPriorityQueue();

    /*
     * Destructor.
     */
    ~MyPriorityQueue();

    /*
     * Add an element to the queue.
     */
    void push(const T& t);

    /*
     * Check what's at the top of the queue.
     */
    T top()const;

    /*
     * Delete the first element in the queue.
     */
    void pop();

    /*
     * Check if queue is empty.
     */
    bool empty()const;

    /*
     * Check the number of elements in the queue.
     */
    unsigned size() const;

private:

    MyVector<T> vector_array;       // The container for the elements in the queue.
    C strictly_larger_operator;     // The comparator for the sorting algorithm in the tree structure

};

template <typename T, typename C>
MyPriorityQueue<T,C>::MyPriorityQueue(){
}

template <typename T, typename C>
MyPriorityQueue<T,C>::~MyPriorityQueue(){
}

template <typename T, typename C>
void MyPriorityQueue<T,C>::push(const T& t){

    // Add the node to the bottom:
    vector_array.push_back(t);
    int index = vector_array.size()-1;
    int parentIndex = (index-(2-index%2))/2;

    while ((index > 0)  // Check if the root node has been reached
           && strictly_larger_operator(vector_array[parentIndex], vector_array[index])) { // Check if the parent node has a longer event time and should be moved down

        // Swap the parent node and the current node
        vector_array[index] = vector_array[parentIndex];
        vector_array[parentIndex] = t;
        index = (index-(2-index%2))/2;
        parentIndex = (index-(2-index%2))/2;
    }

}

template <typename T, typename C>
T MyPriorityQueue<T,C>::top()const{

    return vector_array[0];

}

template <typename T, typename C>
void MyPriorityQueue<T,C>::pop(){

    vector_array[0] = vector_array[vector_array.size() - 1];
    T traversingElement = vector_array[0];
    vector_array.pop_back();

    int index = 0;
    int childIndex = 1;

    while (   ((2*index+1 < vector_array.size()) // Check if current node have any children at all
           && (strictly_larger_operator(vector_array[index], vector_array[index*2+1]))) // Check if the left child has shorter event time
           || ((2*index+2 < vector_array.size()) // Check if current node has less than two children
           && (strictly_larger_operator(vector_array[index], vector_array[index*2+2])))) { // Check if the right child has shorter event time

        if (strictly_larger_operator(vector_array[index*2+2], vector_array[index*2+1])) { // If the left child has stricly shorter event time swap the current node with the left child

            childIndex = index*2+1;

        } else { // Otherwise swap the current node with the right child

            childIndex = index*2+2;

        }

        vector_array[index] = vector_array[childIndex];
        vector_array[childIndex] = traversingElement;
        index = childIndex;
    }

}

template <typename T, typename C>
bool MyPriorityQueue<T,C>::empty()const{

    return vector_array.empty();

}

template <typename T, typename C>
unsigned MyPriorityQueue<T,C>::size()const{

    return vector_array.size();

}

#endif // MY_PRIORITY_QUEUE_H
