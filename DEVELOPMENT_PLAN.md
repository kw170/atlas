o# Atlas Development Plan

This document describes the planned evolution of Atlas from a small 2D
robot simulation into a modular multi-robot autonomy platform. The
versions are milestones, not deadlines. Complete a useful, demonstrable
result at each stage before moving on.

## Product vision

A user provides a high-level mission, selects the available robots and
capabilities, and starts a simulation. Robots explore an environment,
report discoveries, and collaborate to complete the mission. The system
displays robot locations, map knowledge, task progress, and failures.

The long-term architecture separates three responsibilities:

-   **Mission Director:** interprets the user's goal, creates a plan,
    and recommends high-level replanning when important events occur.
-   **Go coordinator:** validates plans, tracks state, assigns tasks,
    handles concurrency, and recovers from failures.
-   **Robots and autonomy components:** perform navigation, exploration,
    mapping, sensing, and other concrete work.

The LLM should not control every movement. Deterministic algorithms
handle low-level navigation and execution.

------------------------------------------------------------------------

## V1 --- Single-robot 2D simulation

**Goal:** One robot can navigate a building, avoid obstacles, and
explore an initially unknown map.

### Features

-   2D grid-based building with walls, rooms, corridors, and obstacles.
-   One simulated robot with position and basic state.
-   Basic movement with collision checks.
-   A\* pathfinding to a destination.
-   Simulated local sensor range.
-   Separate ground-truth world and robot-known map.
-   Reveal map cells as the robot explores.
-   Terminal visualization first; graphical dashboard later in V1.
-   Basic mission such as "explore the building."

### Technology

-   C++20 for world model, robot, navigation, sensors, and simulation
    loop.
-   CMake for building the C++ program.
-   Go for a small coordinator and API, introduced after the standalone
    simulation works.
-   TypeScript / React for the dashboard, introduced after the core
    behavior works.
-   Simple local process communication initially; avoid a message
    broker.

### Milestones

1.  World: create and print the building grid.
2.  Robot: add position, movement, and wall collision checks.
3.  Navigation: implement and test A\*.
4.  Exploration: simulate sensors and unknown-to-known map updates.
5.  Backend: create a Go mission endpoint and connect it to the
    simulator.
6.  Dashboard: display the map, robot, controls, and progress.

### V1 completion criteria

-   The project builds from a clean checkout using documented commands.
-   A robot can move without passing through walls.
-   A\* finds a valid route or reports that no route exists.
-   The robot discovers cells using simulated local observations rather
    than being given the full map.
-   A user can start and reset a basic exploration mission.
-   The current robot position and exploration progress are visible.

**Explicitly out of scope:** multiple robots, LLM planning, ROS 2,
Gazebo, NATS, PostgreSQL, Kubernetes, and reinforcement learning.

------------------------------------------------------------------------

## V2 --- Multi-robot coordination

**Goal:** Multiple robots explore the same environment concurrently.

### Features

-   Three or more robots.
-   Different hardware and software capability combinations.
-   Capability-based task assignment.
-   Concurrent robot execution.
-   Robot status, battery, availability, and heartbeat reporting.
-   Basic collision avoidance and duplicate-work reduction.
-   Shared map updates.
-   Live dashboard showing all robots and tasks.

### Technology

-   Go coordinator with goroutines and channels.
-   C++ simulation with multiple robot instances.
-   PostgreSQL for persistent missions, robots, and tasks when needed.
-   WebSockets for live dashboard updates.
-   A\* or other classical pathfinding.

### Completion criteria

-   Multiple robots can work at the same time.
-   The scheduler assigns tasks only to robots with the required
    capabilities.
-   Robot state and task progress remain consistent.
-   Robots avoid basic collisions and reduce redundant exploration.

------------------------------------------------------------------------

## V3 --- AI Mission Director

**Goal:** A user can describe a mission in natural language and receive
an executable structured plan.

### Features

-   Natural-language mission input.
-   LLM decomposes the goal into structured tasks.
-   Tasks include descriptions, priorities, and required capabilities.
-   Go validates and schedules the proposed plan.
-   Mission Director receives important discoveries or blocked-task
    events.
-   Mission Director can propose a revised plan.
-   Mission completion is evaluated against the original objective.

### Technology

-   Python for the Mission Director service.
-   LLM API with structured outputs or tool calling.
-   Go for validation, scheduling, state, and execution.
-   PostgreSQL for durable plans and mission history.
-   Start with direct HTTP communication; add a broker only when
    justified.

### Completion criteria

-   A natural-language objective becomes a structured, validated plan.
-   The coordinator can execute the plan without giving the LLM control
    of low-level movement.
-   Important events can trigger a useful replan.

------------------------------------------------------------------------

## V4 --- Specialized autonomy capabilities

**Goal:** Robots can use distinct perception, exploration, and mapping
capabilities.

Build these capabilities incrementally; they do not all need to be LLM
agents.

### Candidate capabilities

-   **Exploration:** frontier-based exploration to choose promising
    unknown areas.
-   **Mapping:** progressively more capable mapping and, later, SLAM.
-   **Vision:** detect and classify objects or visible hazards in
    simulated camera images.
-   **Navigation:** improve route planning and obstacle avoidance.
-   **Optional learning experiments:** compare a learned policy with
    classical algorithms; reinforcement learning is not a prerequisite.

### Technology

-   Python for exploration algorithms and ML experiments.
-   OpenCV and optionally YOLO for computer vision.
-   ROS 2 and a SLAM package when the simulation is ready for robotics
    middleware.
-   C++ for performance-sensitive robot-side components.
-   Go interfaces and APIs for integration.

### Completion criteria

-   Capabilities have explicit interfaces and declared requirements.
-   The mission planner can request capabilities.
-   Robots can use overlapping capabilities without being permanently
    tied to one software agent.
-   Results from specialized components can be integrated into the
    shared mission state.

------------------------------------------------------------------------

## V5 --- Distributed systems and reliability

**Goal:** The system continues to behave correctly when components fail,
restart, or become unavailable.

### Features

-   Run autonomy components as independent processes.
-   Asynchronous event and command messaging.
-   Heartbeat-based failure detection.
-   Mark components as intentionally disabled, busy, unavailable, or
    offline.
-   Reassign unfinished tasks after a robot or service failure.
-   Prevent duplicate task execution where possible.
-   Persist mission and task state.
-   Recover unfinished work after coordinator restart.
-   Pause and resume missions.
-   Event history and operational monitoring.

### Technology

-   Go for concurrency, scheduling, and recovery logic.
-   NATS for asynchronous messaging.
-   PostgreSQL transactions and durable state.
-   Docker for repeatable local deployment.
-   gRPC where typed service-to-service APIs are useful.
-   OpenTelemetry for traces and metrics when operational complexity
    warrants it.

### Completion criteria

-   A failed robot or component is detected.
-   Work is reassigned only to a compatible available robot.
-   Mission state survives process restarts.
-   Duplicate messages or retries do not corrupt mission state.

------------------------------------------------------------------------

## V6 --- Advanced robotics simulation and autonomy

**Goal:** Evolve the 2D prototype into a more realistic robotics
simulation platform.

### Features

-   3D environment and physics.
-   Simulated cameras, lidar, and other sensors.
-   ROS 2 integration.
-   SLAM and more realistic navigation.
-   Dynamic obstacle avoidance.
-   Multiple simultaneous missions.
-   More advanced replanning and mission analytics.
-   Configurable robot and capability selection.
-   Optional reinforcement-learning experiments.

### Technology

-   Gazebo and ROS 2.
-   C++ for robot-side components.
-   Python for AI, perception, and experimentation.
-   Go for backend coordination.
-   PostgreSQL and NATS for persistence and messaging.
-   React / TypeScript for mission control.
-   Docker for deployment.

### Completion criteria

-   Robots operate in a realistic simulated environment.
-   The coordinator can manage multiple missions and robots.
-   Mapping, perception, navigation, and mission planning work together
    through defined interfaces.

------------------------------------------------------------------------

## Architecture direction

The intended high-level separation is:

``` text
User / Mission Control UI
          |
      HTTP / WebSocket
          |
     Go Coordinator
     - Mission manager
     - Robot registry
     - Capability registry
     - Task scheduler
     - Event processor
     - Failure manager
          |
   Local APIs initially
   NATS in later versions
          |
   +------+----------------+
   |                       |
Mission Director      Autonomy components
(Python + LLM)        Exploration / Mapping / Vision
   |                       |
   +-----------+-----------+
               |
        Robot simulation
          (C++ initially)
               |
       ROS 2 / Gazebo later
```

This is a target architecture, not a requirement to create every service
immediately. In early versions, keep related code in a small number of
processes.

## Suggested engineering priorities

Across the project, aim for a balance:

-   **Backend and distributed systems:** 40%
-   **Robotics and autonomy:** 25%
-   **AI and specialized capabilities:** 20%
-   **Dashboard and visualization:** 15%

These are rough priorities, not strict quotas. Keep the dashboard
functional enough to demonstrate the system, but spend most effort on
the underlying behavior and reliability.

## Current next actions

1.  Finish the C++ `World` class and print a grid in the terminal.
2.  Add interior walls and a few rooms or corridors.
3.  Implement a `Robot` class and collision-safe movement.
4.  Add A\* and test paths around obstacles.
5.  Add local simulated sensing and map discovery.
6.  Only then begin integrating the Go coordinator.

## Guiding principle

**Make each version a working system, not just a collection of
technologies.** Add complexity when it enables a clear new capability or
teaches an important engineering concept.
