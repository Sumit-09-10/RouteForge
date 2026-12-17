
#pragma once

#include "NetworkGraph.h"
#include <vector>

using namespace std;

class Dijkstra
{
private:
    const NetworkGraph& graph;

public:
    Dijkstra(const NetworkGraph& graph);

    vector<int> findRoute(int sourceRouterId, int destinationRouterId);
};
