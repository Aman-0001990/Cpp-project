#include "route_planner.h"
#include <iostream>
#include <iomanip>

void printPath(const std::vector<Node>& path) {
    if (path.empty()) {
        std::cout << "No path found!" << std::endl;
        return;
    }
    
    std::cout << "Path found! " << path.size() << " steps:\n";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << "(" << path[i].x << ", " << path[i].y << ")";
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
        if ((i + 1) % 5 == 0) std::cout << "\n";
    }
    std::cout << "\n";
}

void printGrid(const std::vector<std::vector<Node>>& grid) {
    if (grid.empty() || grid[0].empty()) return;
    
    int width = grid[0].size();
    int height = grid.size();
    
    // Print column numbers
    std::cout << "   ";
    for (int x = 0; x < width; ++x) {
        std::cout << std::setw(2) << x << " ";
    }
    std::cout << "\n  ";
    for (int x = 0; x < width; ++x) {
        std::cout << "+--";
    }
    std::cout << "+\n";
    
    // Print each row
    for (int y = 0; y < height; ++y) {
        std::cout << y << " |";
        for (int x = 0; x < width; ++x) {
            if (grid[y][x].is_obstacle) {
                std::cout << " # ";
            } else {
                std::cout << " . ";
            }
        }
        std::cout << "| " << y << "\n";
    }
    
    // Print bottom border
    std::cout << "  ";
    for (int x = 0; x < width; ++x) {
        std::cout << "+--";
    }
    std::cout << "+\n   ";
    
    // Print column numbers again
    for (int x = 0; x < width; ++x) {
        std::cout << std::setw(2) << x << " ";
    }
    std::cout << "\n";
}

int main() {
    RoutePlanner planner;
    
    // Get start and end points from user
    int startX, startY, endX, endY;
    
    std::cout << "=== Route Planner Demo ===\n";
    
    // Get start coordinates
    std::cout << "Enter start coordinates (x y, 0-9): ";
    std::cin >> startX >> startY;
    
    // Validate start coordinates
    while (startX < 0 || startX > 9 || startY < 0 || startY > 9) {
        std::cout << "Invalid coordinates! Please enter values between 0 and 9: ";
        std::cin >> startX >> startY;
    }
    
    // Get end coordinates
    std::cout << "Enter end coordinates (x y, 0-9): ";
    std::cin >> endX >> endY;
    
    // Validate end coordinates
    while (endX < 0 || endX > 9 || endY < 0 || endY > 9) {
        std::cout << "Invalid coordinates! Please enter values between 0 and 9: ";
        std::cin >> endX >> endY;
    }
    
    Node start(startX, startY);
    Node end(endX, endY);
    
    std::cout << "\nStart: (" << start.x << ", " << start.y << ")\n";
    std::cout << "End: (" << end.x << ", " << end.y << ")\n\n";
    
    // Find the path
    std::vector<Node> path = planner.findPath(start, end);
    
    // Print the grid with obstacles
    std::cout << "Grid (X: Obstacle, .: Free space):\n";
    std::vector<std::vector<Node>> grid(10, std::vector<Node>(10, Node(0, 0)));
    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            grid[y][x] = Node(x, y);
            if ((x == 3 && y >= 1 && y <= 8) || 
                (x == 5 && y >= 1 && y <= 8) ||
                (x == 7 && y >= 1 && y <= 8)) {
                grid[y][x].is_obstacle = true;
            }
        }
    }
    
    // Mark the path on the grid
    for (const auto& node : path) {
        if ((node.x != start.x || node.y != start.y) && 
            (node.x != end.x || node.y != end.y)) {
            grid[node.y][node.x].is_obstacle = true;  // Temporarily mark path
        }
    }
    
    // Print the grid with the path
    printGrid(grid);
    
    // Print the path coordinates
    printPath(path);
    
    return 0;
}
