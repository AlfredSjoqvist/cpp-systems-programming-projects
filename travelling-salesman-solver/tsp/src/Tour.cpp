
#include <iostream>
#include "Tour.h"
#include "Node.h"
#include "Point.h"

Tour::Tour()
{
    head = nullptr;

}

Tour::~Tour()
{
    if (head != nullptr){
        Node* currentNodePtr = head;
        do {
            Node* nextNodePtr = currentNodePtr->next;
            delete currentNodePtr;
            currentNodePtr = nextNodePtr;

        } while (currentNodePtr != head);
    } else{
        cout << "The tour is already empty!" << endl;
    }
}

void Tour::show()
{
    if (head != nullptr){
        Node* currentNodePtr = head;
        do {
            cout << currentNodePtr->point << endl;

            currentNodePtr = currentNodePtr->next;
        } while (currentNodePtr != head);
    } else{
        cout << "The tour is empty" << endl;
    }
}

void Tour::draw(QGraphicsScene *scene)
{
    if (head != nullptr){
        Node* currentNodePtr = head;
        do {
            currentNodePtr->point.draw(scene);
            currentNodePtr->point.drawTo(currentNodePtr->next->point, scene);

            currentNodePtr = currentNodePtr->next;
        } while (currentNodePtr != head);
    } else{
        cout << "Unable to draw an empty tour" << endl;
    }
}

int Tour::size()
{
    int sum = 0;
    if (head != nullptr){
        Node* currentNodePtr = head;
        do {
            sum++;

            currentNodePtr = currentNodePtr->next;
        } while (currentNodePtr != head);
        return sum;
    } else{
        return sum;
    }
}

double Tour::distance()
{
    double res = 0;
    if (head != nullptr){
        Node* currentNodePtr = head;
        do {
            double dist = currentNodePtr->point.distanceTo(currentNodePtr->next->point);
            res += dist;

            currentNodePtr = currentNodePtr->next;
        } while (currentNodePtr != head);
        return res;
    } else{
        return res;
    }
}

void Tour::insertNearest(Point p)
{
    Node* newNode = new Node(p);

    if (head == nullptr){
        newNode->next = newNode;
        head = newNode;
    } else{
        Node* nearestNode = nullptr;
        double nearestDist = 99999999;

            // Search linked list and keep track of nearest Node & its distance to 'newNode'
            Node* currentNodePtr = head;
            do {

                double dist = newNode->point.distanceTo(currentNodePtr->point);
                if (dist < nearestDist) {   // Check if closer than nearest node, if yes --> replace it.
                    nearestDist = dist;
                    nearestNode = currentNodePtr;
                }

                currentNodePtr = currentNodePtr->next;
            } while (currentNodePtr != head);

        newNode->next = nearestNode->next;  // Fit newNode into linked list
        nearestNode->next = newNode;
    }

}

void Tour::insertSmallest(Point p)
{
    Node* newNode = new Node(p);

    if (head == nullptr){
        newNode->next = newNode;
        head = newNode;
    } else{
        Node* soguhtNode = nullptr;
        double smallestIncrease = 99999999;

            // Search linked list and keep track of where to place new Node for smallest possible increase of total tour distance.
            Node* currentNodePtr = head;
            do {
                double currentDist = currentNodePtr->point.distanceTo(currentNodePtr->next->point);
                                                           // Calculate collective distance to both nodes inbetween which newNode would be placed.
                double newDist = (currentNodePtr->point.distanceTo(newNode->point)) + (newNode->point.distanceTo(currentNodePtr->next->point));
                double increase = newDist - currentDist;

                if (increase < smallestIncrease) {   // Check if closer than nearest node, if yes --> replace it.
                    smallestIncrease = increase;
                    soguhtNode = currentNodePtr;
                }

                currentNodePtr = currentNodePtr->next;
            } while (currentNodePtr != head);

        newNode->next = soguhtNode->next;  // Fit newNode into linked list
        soguhtNode->next = newNode;
    }
}



