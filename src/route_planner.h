#ifndef ROUTE_PLANNER_H
#define ROUTE_PLANNER_H

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cmath>

// Forward declaration of Node struct
struct Node;

class RoutePlanner {
public:
    // Constructor
    RoutePlanner();
    
    // Main function to find the shortest path
    std::vector<Node> findPath(const Node& start, const Node& end);
    
    // Calculate the heuristic value (Euclidean distance)
    double calculateHValue(const Node& current, const Node& end) const;
    
    // Add a node to the open list
    void addToOpen(Node* node);
    
    // Get the next node to explore
    Node* nextNode();
    
    // A* search algorithm
    std::vector<Node> constructPath(Node* current_node) const;
    
    // Check if a node is in the open list
    bool isInOpenList(Node* node) const;
    
private:
    // List of open nodes to explore
    std::vector<Node*> open_list_;
    
    // 2D grid representing the map
    std::vector<std::vector<Node>> grid_;
    
    // Grid dimensions
    int width_;
    int height_;
};

// Node struct to represent each point in the grid
struct Node {
    int x;
    int y;
    double g;  // Cost from start to current node
    double h;  // Heuristic cost from current node to end
    double f;  // Total cost (g + h)
    bool is_obstacle;
    Node* parent;
    
    Node(int x, int y) : x(x), y(y), 
                        g(std::numeric_limits<double>::max()),
                        h(0),
                        f(std::numeric_limits<double>::max()),
                        is_obstacle(false),
                        parent(nullptr) {}
    
    // Overload < operator for priority queue
    bool operator<(const Node& other) const {
        return f > other.f;  // For min-heap
    }
};

#endif // ROUTE_PLANNER_H
