#include "route_planner.h"
#include <algorithm>
#include <queue>

RoutePlanner::RoutePlanner() : width_(0), height_(0) {}

double RoutePlanner::calculateHValue(const Node& current, const Node& end) const {
    // Euclidean distance as heuristic
    return std::sqrt(std::pow(current.x - end.x, 2) + std::pow(current.y - end.y, 2));
}

void RoutePlanner::addToOpen(Node* node) {
    // Check if node is already in open list
    for (auto n : open_list_) {
        if (n->x == node->x && n->y == node->y) {
            // Update the node if the new path is better
            if (node->g < n->g) {
                n->g = node->g;
                n->h = node->h;
                n->f = node->f;
                n->parent = node->parent;
            }
            return;
        }
    }
    // If not in open list, add it
    open_list_.push_back(node);
}

Node* RoutePlanner::nextNode() {
    if (open_list_.empty()) {
        return nullptr;
    }
    
    // Find node with lowest f value
    auto it = std::min_element(open_list_.begin(), open_list_.end(),
        [](const Node* a, const Node* b) { return a->f < b->f; });
    
    // Remove from open list and return
    Node* result = *it;
    open_list_.erase(it);
    return result;
}

std::vector<Node> RoutePlanner::constructPath(Node* current_node) const {
    std::vector<Node> path;
    while (current_node != nullptr) {
        path.push_back(*current_node);
        current_node = current_node->parent;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

bool RoutePlanner::isInOpenList(Node* node) const {
    return std::any_of(open_list_.begin(), open_list_.end(),
        [node](const Node* n) { 
            return n->x == node->x && n->y == node->y; 
        });
}

std::vector<Node> RoutePlanner::findPath(const Node& start, const Node& end) {
    // Initialize grid if not already done
    if (grid_.empty()) {
        // For simplicity, create a 10x10 grid
        width_ = 10;
        height_ = 10;
        grid_.resize(height_, std::vector<Node>(width_, Node(0, 0)));
        
        // Initialize grid with coordinates
        for (int y = 0; y < height_; ++y) {
            for (int x = 0; x < width_; ++x) {
                grid_[y][x] = Node(x, y);
                // Add some obstacles (for demonstration)
                if ((x == 3 && y >= 1 && y <= 8) || 
                    (x == 5 && y >= 1 && y <= 8) ||
                    (x == 7 && y >= 1 && y <= 8)) {
                    grid_[y][x].is_obstacle = true;
                }
            }
        }
    }
    
    // Clear open list
    open_list_.clear();
    
    // Initialize start node
    Node* start_node = &grid_[start.y][start.x];
    start_node->g = 0;
    start_node->h = calculateHValue(*start_node, end);
    start_node->f = start_node->g + start_node->h;
    
    // Add start node to open list
    addToOpen(start_node);
    
    // Directions: up, down, left, right, and diagonals
    const int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1};
    const int dy[] = {0, 0, -1, 1, -1, 1, -1, 1};
    
    while (!open_list_.empty()) {
        // Get the node with lowest f value
        Node* current = nextNode();
        
        // Check if we've reached the end
        if (current->x == end.x && current->y == end.y) {
            return constructPath(current);
        }
        
        // Check all 8 possible neighbors
        for (int i = 0; i < 8; ++i) {
            int new_x = current->x + dx[i];
            int new_y = current->y + dy[i];
            
            // Check if the neighbor is within bounds
            if (new_x < 0 || new_x >= width_ || new_y < 0 || new_y >= height_) {
                continue;
            }
            
            Node* neighbor = &grid_[new_y][new_x];
            
            // Skip if it's an obstacle
            if (neighbor->is_obstacle) {
                continue;
            }
            
            // Calculate new g value (1.0 for straight, 1.414 for diagonal)
            double new_g = current->g + ((i < 4) ? 1.0 : 1.414);
            
            // If this path to neighbor is better
            if (new_g < neighbor->g) {
                neighbor->parent = current;
                neighbor->g = new_g;
                neighbor->h = calculateHValue(*neighbor, end);
                neighbor->f = neighbor->g + neighbor->h;
                
                // Add to open list if not already there
                if (!isInOpenList(neighbor)) {
                    addToOpen(neighbor);
                }
            }
        }
    }
    
    // No path found
    return {};
}
