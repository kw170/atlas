# Atlas

**Atlas** is a modular, game-like autonomous robotics simulation
platform. The long-term goal is to let a user describe a mission,
coordinate a fleet of simulated robots, and watch them explore an
environment, share discoveries, and complete tasks.

The project is being built incrementally. The first release focuses on a
small, reliable 2D simulation rather than a large robotics or AI stack.

## Project goals

-   Build a 2D building environment with rooms, corridors, walls, and
    obstacles.
-   Simulate robots that navigate and discover an initially unknown
    environment.
-   Develop a Go backend that manages missions, robots, and task
    assignment.
-   Add multiple robots and capability-aware coordination.
-   Introduce an LLM-powered Mission Director for natural-language
    mission planning.
-   Add specialized autonomy capabilities such as exploration, mapping,
    and computer vision.
-   Demonstrate reliable distributed-system behavior as components
    become independent.

## Technology direction

  -----------------------------------------------------------------------
  Area                    Technology              Responsibility
  ----------------------- ----------------------- -----------------------
  Backend coordinator     Go                      Missions, task
                                                  scheduling, robot
                                                  state, APIs,
                                                  concurrency

  Simulation and robot    C++                     World model, movement,
  logic                                           navigation, simulated
                                                  sensors

  Frontend                TypeScript / React      Mission controls and
                                                  live visualization

  Mission Director        Python + LLM API        Convert
  (later)                                         natural-language goals
                                                  into structured plans

  Persistence (later)     PostgreSQL              Durable mission, task,
                                                  robot, and event state

  Messaging (later)       NATS                    Asynchronous
                                                  communication between
                                                  independent components

  Robotics middleware     ROS 2                   Robot-side
  (later)                                         communication and
                                                  integration

  3D simulation (later)   Gazebo                  More realistic physics
                                                  and sensor simulation
  -----------------------------------------------------------------------

The initial implementation should remain simple: one C++ simulation
executable and one Go backend process. Add technologies only when a
version requires them.

## Repository structure

The repository is expected to grow toward this layout:

``` text
atlas/
├── README.md
├── DEVELOPMENT_PLAN.md
├── docs/
│   ├── architecture.md
│   └── v1-scope.md
├── backend/                 # Go coordinator and HTTP/WebSocket API
├── simulation/              # C++ 2D simulation
│   ├── CMakeLists.txt
│   ├── include/
│   ├── src/
│   └── build/                # Generated build output; do not commit
└── frontend/                 # React / TypeScript dashboard
```

The exact directories will be added as the corresponding parts of the
project are implemented.

## Current development focus: V1

V1 is a single-robot 2D exploration prototype.

Initial milestones:

1.  Create a grid-based building world.
2.  Add a robot with a position and basic movement.
3.  Implement A\* pathfinding around obstacles.
4.  Simulate local sensor readings and reveal unknown cells.
5.  Add a Go backend to create and control a mission.
6.  Add a dashboard to display the map, robot, and mission progress.

The first checkpoint is intentionally smaller: compile and run the C++
program so it prints a building grid in the terminal.

## Development environment

The recommended environment is **WSL 2 running Ubuntu**, with the
repository stored inside the Linux filesystem (for example,
`~/projects/atlas`) rather than under `/mnt/c`.

Core tools:

-   Git
-   Go
-   GCC / G++
-   CMake
-   Node.js and npm (when starting the frontend)
-   Visual Studio Code with the WSL extension (optional, recommended)

Build the C++ simulation from the `simulation/` directory:

``` bash
cmake -S . -B build
cmake --build build
./build/atlas_sim
```

## Engineering principles

-   Build a working end-to-end slice at every version.
-   Keep responsibilities clear between the Go coordinator and C++
    simulator.
-   Prefer understandable, testable code over premature abstractions.
-   Keep the initial simulation deterministic and easy to debug.
-   Do not introduce microservices, message brokers, databases, ROS 2,
    or 3D physics before they solve a real project need.
-   Document important architecture decisions as the project evolves.

## Status

**Current version:** V1 --- foundational 2D single-robot simulation\
**Current milestone:** Building the world grid and printing it in the
terminal
