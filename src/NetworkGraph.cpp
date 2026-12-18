
#include "NetworkGraph.h"

#include <algorithm>
#include <stdexcept>
#include <iostream>

using namespace std;

void NetworkGraph::addRouter(int routerId)
{
    if (routerId <= 0)
    {
        throw invalid_argument("Invalid Router ID");
    }

    adjacencyList.emplace(routerId, vector<pair<int, int>>());
}

void NetworkGraph::addConnection(int sourceId, int destinationId, int latency)
{
    if (!hasRouter(sourceId) || !hasRouter(destinationId))
    {
        throw invalid_argument("One or both routers do not exist");
    }

    if (sourceId == destinationId)
    {
        throw invalid_argument("A router cannot connect to itself.");
    }

    if (latency <= 0)
    {
        throw invalid_argument("Invalid Latency value");
    }

    for (const auto& connection : adjacencyList[sourceId])
    {
        if (connection.first == destinationId)
        {
            throw invalid_argument("Connection already exists.");
        }
    }

    adjacencyList[sourceId].push_back({destinationId, latency});
    adjacencyList[destinationId].push_back({sourceId, latency});
}

void NetworkGraph::displayGraph() const
{
    for (const auto& router : adjacencyList)
    {
        cout << "Router " << router.first << ": ";

        for (const auto& connection : router.second)
        {
            cout << " -> Router " << connection.first
                 << " (Latency: " << connection.second << ")";
        }

        cout << endl;
    }
}

bool NetworkGraph::hasRouter(int routerId) const
{
    return adjacencyList.find(routerId) != adjacencyList.end();
}

const vector<pair<int, int>>& NetworkGraph::getNeighbors(int routerId) const
{
    auto it = adjacencyList.find(routerId);

    if (it == adjacencyList.end())
    {
        throw invalid_argument("Router does not exist");
    }

    return it->second;
}

void NetworkGraph::disableConnection(int sourceId, int destinationId)
{
    if (!hasRouter(sourceId) || !hasRouter(destinationId))
    {
        throw invalid_argument("One or both routers do not exist");
    }

    auto& sourceNeighbors = adjacencyList[sourceId];
    auto& destinationNeighbors = adjacencyList[destinationId];

    auto sourceIt = find_if(
        sourceNeighbors.begin(),
        sourceNeighbors.end(),
        [destinationId](const pair<int, int>& connection)
        {
            return connection.first == destinationId;
        }
    );

    if (sourceIt == sourceNeighbors.end())
    {
        throw invalid_argument("Connection does not exist");
    }

    auto destinationIt = find_if(
        destinationNeighbors.begin(),
        destinationNeighbors.end(),
        [sourceId](const pair<int, int>& connection)
        {
            return connection.first == sourceId;
        }
    );

    sourceNeighbors.erase(sourceIt);
    destinationNeighbors.erase(destinationIt);
}
