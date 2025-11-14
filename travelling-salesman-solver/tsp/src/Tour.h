// This file handles the Tour.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019


#ifndef TOUR_H
#define TOUR_H

#include "Node.h"
#include "Point.h"
#include "set"

class Tour {
public:


    /*
     * Constructor
     */
    Tour();

    /*
     * Destructor
     */
    ~Tour();

    /*
     * Prints all the node coordinates
     */
    void show();

    /*
     * Draws the nodes and the paths in between in a window
     */
    void draw(QGraphicsScene* scene);

    /*
     * Returns the number of nodes
     */
    int size();

    /*
     * Returns the total distance between all the nodes
     */
    double distance();

    /*
     * Creates new Node from given point and inserts it behind the nearest other node in tour.
     */
    void insertNearest(Point p);

    /*
     * Creates new Node from given point and inserts it behind another node
     * in tour with minimal increase to total tour distance.
     */
    void insertSmallest(Point p);


private:

    Node* head;
};

#endif // TOUR_H
