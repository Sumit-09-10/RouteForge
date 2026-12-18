
#pragma once

#include <utility>
#include <vector>
#include <unordered_map>

using namespace std;

class NetworkGraph
{
private:
    unordered_map<int, vector<pair<int, int>>> adjacencyList;

public:
    void addRouter(int routerId);

    void addConnection(int sourceId, int destinationId, int latency);

    void displayGraph() const;

    bool hasRouter(int routerId) const;

    const vector<pair<int, int>>& getNeighbors(int routerId) const;

    void disableConnection(int sourceId, int destinationId);
};
