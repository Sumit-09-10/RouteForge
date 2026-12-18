
# RouteForge — Architecture

RouteForge is a C++ project that simulates a small computer network using routers and connections.

The project is divided into five classes:

- **Router:** Stores the ID and name of each router.
- **NetworkGraph:** Stores routers and their connections using an adjacency list.
- **BFS:** Finds a route with the minimum number of hops.
- **Dijkstra:** Finds a route with the minimum total latency.
- **NetworkSimulator:** Brings everything together and handles network operations.

## How It Works

The program creates a network of five routers and connects them with different latency values. It then finds routes using BFS and Dijkstra.

It also allows a connection to be disabled and checks how the route changes after the failure.

## Technologies Used

- C++
- OOP
- Data Structures and Algorithms
- STL
- CMake

## Project Scope

This is a terminal-based simulation. It does not establish real network connections or transmit actual packets.
