
#pragma once

class World;

enum class MapType {
    Office,
    Warehouse,
    Hospital
};

void loadMap(World& world, MapType map);
