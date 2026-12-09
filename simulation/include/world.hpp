
#pragma once

#include <vector>
#include "maps.hpp"
#include "position.hpp"

class World {
public:
    explicit World(MapType map = MapType::Office);

    void print(
        int robotX,
        int robotY,
        const std::vector<Position>& path,
        Position goal
    ) const;

    bool isWalkable(int x, int y) const;

    int getWidth() const;

private:
    int width;
    int height;
    std::vector<std::vector<int>> grid;

    void initializeGrid(int w, int h);

    friend void loadMap(World& world, MapType map);
};
