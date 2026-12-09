
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

#include "world.hpp"
#include "robot.hpp"
#include "pathfinder.hpp"

int main() {
    // Select the map.
    World world(MapType::Warehouse);

    // Create robot.
    Robot robot(2, 2);

    // Create pathfinder.
    Pathfinder pathfinder;

    // Define start and goal positions.
    Position start{robot.getX(), robot.getY()};
    Position goal{15, 8};

    world.print(
          robot.getX(),
          robot.getY(),
          {},
          goal
      );

    // Find a path.
    std::vector<Position> path =
        pathfinder.findPath(world, start, goal);

    // Display the result.
    if (path.empty()) {
        std::cout << "No path found.\n";
    } else {
        std::cout << "Path found!\n";

        std::cout << "Start: ("
                  << start.x << ", " << start.y << ")\n";

        std::cout << "Goal: ("
                  << goal.x << ", " << goal.y << ")\n";

        std::cout << "Path length: "
                  << path.size() << "\n\n";

        // for (const Position& position : path) {
        //     std::cout << "("
        //               << position.x << ", "
        //               << position.y << ")\n";
        // }
    }

    // Display the map with the robot's current position.
    std::cout << "\nWarehouse map:\n";
        world.print(
        robot.getX(),
        robot.getY(),
        path,
        goal
    );

  std::cout << "Starting robot movement...\n";

  for (size_t i = 1; i < path.size(); i++) {

      // Move robot to the next position.
      if (!robot.moveTo(path[i], world)) {
          std::cout << "Movement failed!\n";
          return 1;
      }

      // Clear terminal.
      std::cout << "\033[2J\033[H";

      // Display updated map.
      world.print(
          robot.getX(),
          robot.getY(),
          path,
          goal
      );

      // Display current position.
      std::cout << "\nRobot position: ("
                << robot.getX() << ", "
                << robot.getY() << ")\n";

      // Wait 300 milliseconds.
      std::this_thread::sleep_for(
          std::chrono::milliseconds(500)
      );
  }

  std::cout << "\nMission complete!\n";

    return 0;
}
