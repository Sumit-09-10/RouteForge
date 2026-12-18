
#pragma once

#include "NetworkGraph.h"
#include <vector>

using namespace std;

class NetworkSimulator
{
private:
    NetworkGraph graph;

public:
    NetworkSimulator();

    void displayTopology() const;

    vector<int> findMinimumHopRoute(int sourceId, int destinationId);

    vector<int> findMinimumLatencyRoute(int sourceId, int destinationId);

    void disableConnection(int sourceId, int destinationId);
};
