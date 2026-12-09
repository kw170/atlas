
#include "pathfinder.hpp"

#include <algorithm>
#include <cstdlib>
#include <queue>
#include <unordered_map>
#include <vector>

// Convert a position into a unique integer key.
// This lets us use Position in an unordered_map.
int positionKey(Position p, int width) {
    return p.y * width + p.x;
}

// Manhattan distance heuristic.
int heuristic(Position a, Position b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

struct Node {
    Position position;
    int gCost;
    int hCost;

    int fCost() const {
        return gCost + hCost;
    }
};

// Priority queue comparator: lowest fCost first.
struct CompareNodes {
    bool operator()(const Node& a, const Node& b) const {
        return a.fCost() > b.fCost();
    }
};

std::vector<Position> Pathfinder::findPath(
    const World& world,
    Position start,
    Position goal
) {
    const int width = world.getWidth();

    // Four possible movement directions.
    const int directions[4][2] = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1}
    };

    // Open set: nodes waiting to be explored.
    std::priority_queue<
        Node,
        std::vector<Node>,
        CompareNodes
    > openSet;

    // Best known cost from start to each position.
    std::unordered_map<int, int> gCosts;

    // Parent of each position, used to reconstruct the path.
    std::unordered_map<int, Position> parents;

    int startKey = positionKey(start, width);

    gCosts[startKey] = 0;

    openSet.push({
        start,
        0,
        heuristic(start, goal)
    });

    while (!openSet.empty()) {
        Node current = openSet.top();
        openSet.pop();

        int currentKey = positionKey(current.position, width);

        // Ignore outdated entries in the priority queue.
        if (current.gCost != gCosts[currentKey]) {
            continue;
        }

        // Goal reached: reconstruct the path.
        if (current.position == goal) {
            std::vector<Position> path;

            Position step = goal;

            while (!(step == start)) {
                path.push_back(step);

                int key = positionKey(step, width);
                step = parents.at(key);
            }

            path.push_back(start);

            std::reverse(path.begin(), path.end());

            return path;
        }

        // Explore all four neighbors.
        for (const auto& direction : directions) {
            Position neighbor{
                current.position.x + direction[0],
                current.position.y + direction[1]
            };

            // Skip walls and positions outside the map.
            if (!world.isWalkable(neighbor.x, neighbor.y)) {
                continue;
            }

            int neighborKey = positionKey(neighbor, width);

            int tentativeGCost = current.gCost + 1;

            // Skip if we already found an equal or cheaper route.
            if (gCosts.count(neighborKey) &&
                tentativeGCost >= gCosts[neighborKey]) {
                continue;
            }

            // Record the better route.
            gCosts[neighborKey] = tentativeGCost;
            parents[neighborKey] = current.position;

            int hCost = heuristic(neighbor, goal);

            openSet.push({
                neighbor,
                tentativeGCost,
                hCost
            });
        }
    }

    // No route exists.
    return {};
}
