#include "world.hpp"
#include "maps.hpp"
#include <iostream>

World::World(MapType map)
    : width(0), height(0) {
    loadMap(*this, map);
}

void World::initializeGrid(int w, int h) {
    width = w;
    height = h;

    // 0 = open space, 1 = wall
    grid.assign(height, std::vector<int>(width, 0));

    // Outer walls
    for (int x = 0; x < width; x++) {
        grid[0][x] = 1;
        grid[height - 1][x] = 1;
    }

    for (int y = 0; y < height; y++) {
        grid[y][0] = 1;
        grid[y][width - 1] = 1;
    }
}


void World::print(
    int robotX,
    int robotY,
    const std::vector<Position>& path,
    Position goal
) const {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            // Robot takes highest priority.
            if (x == robotX && y == robotY) {
                std::cout << "R ";
            }
            // Display goal.
            else if (x == goal.x && y == goal.y) {
                std::cout << "G ";
            }
            // Display planned path.
            else {
                bool isPath = false;

                for (const Position& position : path) {
                    if (position.x == x && position.y == y) {
                        isPath = true;
                        break;
                    }
                }

                if (isPath) {
                    std::cout << "* ";
                }
                else if (grid[y][x] == 1) {
                    std::cout << "# ";
                }
                else {
                    std::cout << ". ";
                }
            }
        }

        std::cout << '\n';
    }
}


bool World::isWalkable(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return false;
    }

    return grid[y][x] == 0;
}

int World::getWidth() const {
    return width;
}