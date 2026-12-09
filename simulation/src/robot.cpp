#include "robot.hpp"

#include <cstdlib>

Robot::Robot(int startX, int startY)
    : x(startX), y(startY) {
}

bool Robot::move(int dx, int dy, const World& world) {
    int newX = x + dx;
    int newY = y + dy;

    if (!world.isWalkable(newX, newY)) {
        return false;
    }

    x = newX;
    y = newY;

    return true;
}

void Robot::followPath(
    const std::vector<Position>& path,
    const World& world
) {
    for (size_t i = 1; i < path.size(); i++) {

        if (moveTo(path[i], world)) {
            return;
        }
    }
}

bool Robot::moveTo(
    Position target,
    const World& world
) {
    // Calculate Manhattan distance.
    int distance =
        std::abs(target.x - x) +
        std::abs(target.y - y);

    // Only allow movement to an adjacent cell.
    if (distance != 1) {
        return false;
    }

    // Calculate movement direction.
    int dx = target.x - x;
    int dy = target.y - y;

    return move(dx, dy, world);
}

int Robot::getX() const {
    return x;
}

int Robot::getY() const {
    return y;
}