#pragma once

#include "world.hpp"
#include "position.hpp"
#include <vector>

class Pathfinder {
public:
    std::vector<Position> findPath(
        const World& world,
        Position start,
        Position goal
    );
};