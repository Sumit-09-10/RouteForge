
# Algorithms Used in RouteForge

RouteForge uses two graph algorithms to find routes between routers: BFS and Dijkstra's algorithm.

Both algorithms find a path, but they work differently. BFS focuses on the number of hops, while Dijkstra focuses on the total latency.

## 1. Breadth-First Search (BFS)

BFS is used to find a route with the minimum number of connections between the source and destination routers.

It visits neighboring routers level by level using a queue.

### How it works

1. Start from the source router.
2. Add it to the queue and mark it as visited.
3. Take a router from the front of the queue.
4. Visit its unvisited neighboring routers.
5. Store the previous router for each newly visited router.
6. Continue until the destination is reached.
7. Use the stored parent information to build the final route.

### Data Structures Used

- **Queue:** Keeps track of which router should be visited next.
- **Unordered Set:** Stores visited routers to avoid visiting them again.
- **Unordered Map:** Stores the parent of each router to rebuild the route.

### Time and Space Complexity

- Time Complexity: O(V + E)
- Space Complexity: O(V)

Here, V represents the number of routers and E represents the number of connections.

### Example

For the RouteForge network, BFS finds this route:

`101 -> 103 -> 104`

This route uses two connections, which is the minimum number of hops.

---

## 2. Dijkstra's Algorithm

Dijkstra's algorithm is used to find the route with the lowest total latency.

Unlike BFS, it considers the latency of each connection while selecting a route.

### How it works

1. Start from the source router and set its distance to zero.
2. Add the source router to a priority queue.
3. Pick the router with the smallest known distance.
4. Check all its neighboring routers.
5. Calculate the distance to each neighbor through the current router.
6. If a shorter route is found, update its distance and parent.
7. Continue until the destination is reached or there are no more routers to process.
8. Use the parent information to build the final route.

### Data Structures Used

- **Priority Queue:** Selects the router with the smallest distance first.
- **Unordered Map (distance):** Stores the shortest known distance to each router.
- **Unordered Map (parent):** Stores the previous router in the selected path.

### Time and Space Complexity

- Time Complexity: O((V + E) log V)
- Space Complexity: O(V)

Here, V represents the number of routers and E represents the number of connections.

### Example

For the RouteForge network, Dijkstra finds this route:

`101 -> 102 -> 103 -> 104`

The total latency is:

`5 + 8 + 3 = 16`

This is lower than the alternative route through router 103 directly, which has a total latency of 23.

---

## 3. Difference Between BFS and Dijkstra

| BFS | Dijkstra |
|---|---|
| Finds the route with minimum hops. | Finds the route with minimum total latency. |
| Does not consider connection weights. | Considers connection weights. |
| Uses a queue. | Uses a priority queue. |
| Suitable for unweighted shortest paths. | Suitable for graphs with non-negative weights. |

## 4. Network Failure and Route Recalculation

RouteForge also includes a basic network failure simulation.

When a connection is disabled, it is removed from the adjacency list. The routing algorithm then works with the updated network to find a new route.

For example, when the connection between routers 102 and 103 is disabled, Dijkstra finds a different route:

`101 -> 103 -> 104`

This shows how the simulator handles a connection failure and recalculates the route.
