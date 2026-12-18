
#include "BFS.h"

#include <stdexcept>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>

using namespace std;

BFS::BFS(const NetworkGraph& graph) : graph(graph) {}

vector<int> BFS::findRoute(int sourceRouterId, int destinationRouterId)
{
    if (!graph.hasRouter(sourceRouterId) ||
        !graph.hasRouter(destinationRouterId))
    {
        throw invalid_argument("One or both routers do not exist");
    }

    queue<int> q;
    unordered_set<int> visited;
    unordered_map<int, int> parent;

    q.push(sourceRouterId);
    visited.insert(sourceRouterId);

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        if (current == destinationRouterId)
        {
            vector<int> path;

            for (int at = destinationRouterId;
                 at != sourceRouterId;
                 at = parent[at])
            {
                path.push_back(at);
            }

            path.push_back(sourceRouterId);

            reverse(path.begin(), path.end());

            return path;
        }

        for (const auto& neighbor : graph.getNeighbors(current))
        {
            int neighborId = neighbor.first;

            if (visited.find(neighborId) == visited.end())
            {
                visited.insert(neighborId);
                parent[neighborId] = current;
                q.push(neighborId);
            }
        }
    }

    return {};
}
