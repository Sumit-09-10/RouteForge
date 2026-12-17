
#include "Dijkstra.h"

#include <stdexcept>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <functional>
#include <limits>

using namespace std;

Dijkstra::Dijkstra(const NetworkGraph& graph) : graph(graph) {}

vector<int> Dijkstra::findRoute(int sourceRouterId, int destinationRouterId)
{
    if (!graph.hasRouter(sourceRouterId) ||
        !graph.hasRouter(destinationRouterId))
    {
        throw invalid_argument("One or both routers do not exist");
    }

    // Minimum distance from source to each discovered router
    unordered_map<int, int> distance;

    // Parent router for path reconstruction
    unordered_map<int, int> parent;

    // Min-heap: {distance, routerId}
    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    distance[sourceRouterId] = 0;
    pq.push({0, sourceRouterId});

    while (!pq.empty())
    {
        int currentDistance = pq.top().first;
        int currentRouter = pq.top().second;

        pq.pop();

        // Ignore outdated priority queue entries
        if (currentDistance > distance[currentRouter])
        {
            continue;
        }

        // Destination reached with its minimum distance
        if (currentRouter == destinationRouterId)
        {
            break;
        }

        for (const auto& neighbor : graph.getNeighbors(currentRouter))
        {
            int neighborId = neighbor.first;
            int latency = neighbor.second;

            if (currentDistance > numeric_limits<int>::max() - latency)
            {
                continue;
            }

            int newDistance = currentDistance + latency;

            if (distance.find(neighborId) == distance.end() ||
                newDistance < distance[neighborId])
            {
                distance[neighborId] = newDistance;
                parent[neighborId] = currentRouter;

                pq.push({newDistance, neighborId});
            }
        }
    }

    // No route exists
    if (distance.find(destinationRouterId) == distance.end())
    {
        return {};
    }

    // Reconstruct shortest path
    vector<int> path;

    int current = destinationRouterId;

    while (current != sourceRouterId)
    {
        path.push_back(current);
        current = parent.at(current);
    }

    path.push_back(sourceRouterId);

    reverse(path.begin(), path.end());

    return path;
}
