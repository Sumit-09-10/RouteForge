
# Algorithms Used

RouteForge uses two graph algorithms to find routes between routers.

## 1. Breadth-First Search (BFS)

BFS finds a route with the minimum number of hops. It uses a queue to visit routers level by level.

**Data Structures:** Queue, Unordered Set, Unordered Map.

**Time Complexity:** O(V + E)

**Example Route:** 101 -> 103 -> 104

## 2. Dijkstra's Algorithm

Dijkstra finds a route with the minimum total latency. It uses a priority queue to process the router with the smallest distance first.

**Data Structures:** Priority Queue, Unordered Map.

**Time Complexity:** O((V + E) log V)

**Example Route:** 101 -> 102 -> 103 -> 104

## 3. Difference

- BFS focuses on the number of connections.
- Dijkstra focuses on the total latency of connections.

## 4. Network Failure

When a connection is disabled, it is removed from the graph. Dijkstra is then used again to find a route in the updated network.
