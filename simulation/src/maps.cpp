
#include "maps.hpp"
#include "world.hpp"

void loadMap(World& world, MapType map) {

    switch (map) {

        case MapType::Office: {
            world.initializeGrid(20, 12);

            for (int y = 1; y < world.height - 1; y++) {
                world.grid[y][6] = 1;
                world.grid[y][13] = 1;
            }

            for (int x = 1; x < world.width - 1; x++) {
                world.grid[6][x] = 1;
            }

            world.grid[3][6] = 0;
            world.grid[8][13] = 0;
            world.grid[6][10] = 0;
            break;
        }

        case MapType::Warehouse: {
            world.initializeGrid(24, 14);

            for (int y = 2; y < 12; y++) {
                world.grid[y][6] = 1;
                world.grid[y][12] = 1;
                world.grid[y][18] = 1;
            }

            world.grid[7][6] = 0;
            world.grid[4][12] = 0;
            world.grid[9][18] = 0;

            for (int x = 1; x < 23; x++) {
                world.grid[5][x] = 1;
            }

            world.grid[5][3] = 0;
            world.grid[5][15] = 0;
            break;
        }

        case MapType::Hospital: {
            world.initializeGrid(24, 16);

            for (int y = 1; y < 15; y++) {
                world.grid[y][8] = 1;
                world.grid[y][16] = 1;
            }

            for (int x = 1; x < 23; x++) {
                world.grid[5][x] = 1;
                world.grid[10][x] = 1;
            }

            world.grid[3][8] = 0;
            world.grid[7][8] = 0;
            world.grid[12][8] = 0;

            world.grid[3][16] = 0;
            world.grid[7][16] = 0;
            world.grid[12][16] = 0;

            world.grid[5][4] = 0;
            world.grid[5][12] = 0;
            world.grid[5][20] = 0;

            world.grid[10][4] = 0;
            world.grid[10][12] = 0;
            world.grid[10][20] = 0;
            break;
        }
    }
}
