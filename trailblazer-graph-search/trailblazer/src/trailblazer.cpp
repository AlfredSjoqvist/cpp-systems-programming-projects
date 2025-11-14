// This file contains the search algorithms for the trailblazer program.
// Names:  Axel Nyström & Alfred Sjöqvist
// LiU-ID: axeny840     & alfsj019

#include "costs.h"
#include "trailblazer.h"
#include <queue>
#include "pqueue.h"
using namespace std;


/*
 * Common helper function used by all algorithms to make the path between start node and end node.
 */
vector<Node*> constructPath(Vertex* start, Vertex* end){
    vector<Node*> path;

    Node* node = end;
    while (true) {
        path.push_back(node);
        if (node == start){
            break;
        }
        node = node->previous;
    }

    vector<Node*> reversedPath;
    for (auto it = path.rbegin() ; it != path.rend() ; it++){
        reversedPath.push_back(*it);
    }
    cout << (reversedPath.size() == path.size()) << endl;
    return reversedPath;
}


/*
 * Finds the path between start and end node using depth-first search.
 */
vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    graph.resetData();


    Stack<Node*> nodes;
    nodes.push(start);

    while (!nodes.isEmpty()) {
        Node* nextNode = nodes.top();
        nextNode->setColor(GREEN);
        nodes.pop();

        if(nextNode == end){
            return (constructPath(start, end));
        }

        vector<Node*> newNeighbours;
        for (Node* node : graph.getNeighbors(nextNode)){
            if (!node->visited){
                node->visited = true;
                node->setColor(YELLOW);
                node->previous = nextNode;
                nodes.push(node);

                newNeighbours.push_back(node);
            }
        }
        if (newNeighbours.empty()){
            nextNode->setColor(GRAY);
        }

    }
    return {};
}


/*
 * Finds the path between start and end node using breadth-first search.
 */
vector<Node *> breadthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    graph.resetData();


    queue<Node*> nodes;
    nodes.push(start);

    while (!nodes.empty()) {
        Node* nextNode = nodes.front();
        nextNode->setColor(GREEN);
        nodes.pop();

        if(nextNode == end){
            return (constructPath(start, end));
        }

        vector<Node*> newNeighbours;
        for (Node* node : graph.getNeighbors(nextNode)){
            if (!node->visited){
                node->visited = true;
                node->setColor(YELLOW);
                node->previous = nextNode;
                nodes.push(node);

                newNeighbours.push_back(node);
            }
        }
        if (newNeighbours.empty()){
            nextNode->setColor(GRAY);
        }

    }

    return {};
}



/*
 * Finds the path between start and end node using dijkstras search.
 */
vector<Node *> dijkstrasAlgorithm(BasicGraph& graph, Vertex* start, Vertex* end) {

    graph.resetData();

    //p_queue
    PriorityQueue<Node*> nodes;
    nodes.enqueue(start, start->cost);  // start->cost should be 0 by default following reset.

    while (!nodes.isEmpty()) {
        Node* nextNode = nodes.dequeue();
        nextNode->setColor(GREEN);

        if(nextNode == end){
            return (constructPath(start, end));
        }

        vector<Node*> newNeighbours;
        for (Node* node : graph.getNeighbors(nextNode)){
            if (!node->visited){
                node->visited = true;
                node->setColor(YELLOW);
                node->previous = nextNode;

                node->cost = node->previous->cost + node->previous->heuristic(node);    // Cost for neighbour equals cost for current node plus cost from current node to neighbour.
                nodes.enqueue(node, node->cost);

                newNeighbours.push_back(node);
            } else if (node->visited && (node->cost > nextNode->cost + nextNode->heuristic(node))){     // Check if shorter path to neighbour has been found through current node.
                node->previous = nextNode;
                node->cost = node->previous->cost + node->previous->heuristic(node);
                nodes.changePriority(node, node->cost);     // A shorter path was found, update internal cost and priority as well as previous-member.
            }
        }
        if (newNeighbours.empty()){
            nextNode->setColor(GRAY);
        }

    }

    return {};
}


/*
 * Finds the path between start and end node using A-star search.
 */
vector<Node *> aStar(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();

    //p_queue
    PriorityQueue<Node*> nodes;
    nodes.enqueue(start, start->cost);

    while (!nodes.isEmpty()) {
        Node* nextNode = nodes.dequeue();
        nextNode->setColor(GREEN);

        if(nextNode == end){
            return (constructPath(start, end));
        }

        vector<Node*> newNeighbours;    // Only for color-purposes
        for (Node* node : graph.getNeighbors(nextNode)){
            if (!node->visited){
                node->visited = true;
                node->setColor(YELLOW);
                node->previous = nextNode;

                node->cost = node->previous->cost + node->previous->heuristic(node);
                nodes.enqueue(node, node->cost + node->heuristic(end));     // Priority includes "cost" from node to end.

                newNeighbours.push_back(node);
            } else if (node->visited && (node->cost > nextNode->cost + nextNode->heuristic(node))){
                node->previous = nextNode;
                node->cost = node->previous->cost + node->previous->heuristic(node);
                nodes.changePriority(node, node->cost + node->heuristic(end));
            }
        }
        if (newNeighbours.empty()){
            nextNode->setColor(GRAY);
        }

    }

    return {};
}



