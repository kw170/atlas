#pragma once

#include "world.hpp"

class Robot {
public:
    Robot(int startX, int startY);

    bool move(int dx, int dy, const World& world);

    bool moveTo(Position target, const World& world);

    int getX() const;
    int getY() const;



    void followPath(
        const std::vector<Position>& path,
        const World& world
    );

private:
    int x;
    int y;
};