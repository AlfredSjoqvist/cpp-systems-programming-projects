// This file handles the functionality for the MyVector-class.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019
#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include "MyException.h"
#include <array>

template <typename T>
class MyVector
{

public:

    /*
     * Helper function for the copy constructor and copy assignment operator.
     */
    void copyOther(const MyVector& other);

    /*
     * Constructor.
     */
    MyVector();

    /*
     * Destructor.
     */
    ~MyVector();

    /*
     * Copy constructor.
     */
    MyVector(const MyVector& other);

    /*
     * Copy assignment operator.
     */
    MyVector& operator =(const MyVector& other);

    /*
     * Add element to the end of the list.
     */
    void push_back(const T&);

    /*
     * Delete the last element of the list.
     */
    void pop_back();

    /*
     * Return a reference to index i.
     */
    T& operator[](unsigned i);

    /*
     * Return a const reference to index i.
     */
    const T& operator[](unsigned i)const;

    /*
     * Check if list is empty.
     */
    bool empty()const;

    /*
     * Delete the contents of the list.
     */
    void clear();

    /*
     * Return the number of elements in the list.
     */
    unsigned size()const;

    /*
     * Return a reference to the beginning of the list.
     */
    T* begin();

    /*
     * Return a reference to the end of the list.
     */
    T* end();


private:

    unsigned capacity;             // The current total capacity of the storage.
    unsigned numberOfElements;     // The number of elements contained in the array.
    T* storage;                    // std::array that contains the elements.

};


template<typename T>
void MyVector<T>::copyOther(const MyVector& other) {
    capacity = other.capacity;
    numberOfElements = other.numberOfElements;
    storage = new T[capacity]; // deep copy
    std::copy(other.storage, other.storage + numberOfElements, storage);
}


template<typename T>
MyVector<T>::MyVector(){
    storage = new T[1];
    capacity = 1;
    numberOfElements = 0;
}


template<typename T>
MyVector<T>::~MyVector(){
    delete[] storage;
}


template<typename T>
MyVector<T>::MyVector(const MyVector& other){
    copyOther(other);
}


template<typename T>
MyVector<T>& MyVector<T>::operator =(const MyVector& other){
    if (this != &other) {
        delete[] storage;
        copyOther(other);
    }
    return *this;
}


template<typename T>
void MyVector<T>::push_back(const T& e){

    if (numberOfElements == capacity){
        T* newArray;
        newArray = new T[2*capacity];
        for (int i=0 ; i < capacity ; i++){
            newArray[i] = storage[i];
        }
        newArray[capacity] = e;
        capacity = capacity*2;

        delete[] storage;

        storage = newArray;

    } else{
        storage[numberOfElements] = e;
    }

    numberOfElements++;


    //Increase time complexity to
    //int res = 0;
    //for (int i=0 ; i < numberOfElements ; i++){
     //   res += i;
    //}
}


template<typename T>
void MyVector<T>::pop_back(){

    numberOfElements--;

}


template<typename T>
T& MyVector<T>::operator[](unsigned i){

    T& storagePointer = storage[i];
    return storagePointer;

}


template<typename T>
const T& MyVector<T>::operator[](unsigned i)const{

    const T& storagePointer = storage[i];
    return storagePointer;

}


template<typename T>
bool MyVector<T>::empty()const{

    return (numberOfElements == 0);
}


template<typename T>
void MyVector<T>::clear(){

    delete[] storage;
    storage = new T[1];
    capacity = 1;
    numberOfElements = 0;
}


template<typename T>
unsigned MyVector<T>::size()const{

    return numberOfElements;

}


template<typename T>
T* MyVector<T>::begin(){

    return &storage[0];

}


template<typename T>
T* MyVector<T>::end(){

    return &storage[numberOfElements];

}

#endif // MY_VECTOR_H
