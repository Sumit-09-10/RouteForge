# RouteForge — Network Routing Simulator

RouteForge is a simple C++ project that simulates how routers connect and communicate in a small network.

It uses graph algorithms to find routes and demonstrates what happens when a network connection fails.

## Features

- Create routers and connect them with different latency values.
- Find minimum-hop routes using BFS.
- Find minimum-latency routes using Dijkstra's algorithm.
- Simulate network connection failures.
- Recalculate routes after a connection is disabled.
- Handle invalid routers and connections.

## Technologies Used

- C++
- Object-Oriented Programming
- Data Structures and Algorithms
- C++ STL
- CMake

## Project Structure

```text
RouteForge/
├── include/       # Header files
├── src/           # Source files
├── docs/          # Project documentation
├── tests/         # Test cases
├── CMakeLists.txt
└── README.md
```

## How to Build and Run

Make sure CMake and a C++ compiler are installed.

```bash
cmake -S . -B build
cmake --build build
```

Run the program:

**Windows:**
```powershell
.\build\RouteForge.exe
```

## What I Learned

Building RouteForge helped me practise C++ OOP concepts, graph representation, BFS, Dijkstra's algorithm, and basic error handling.

## Project Scope

RouteForge is a terminal-based simulation. It does not create real network connections or transmit actual data packets.