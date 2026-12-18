
#pragma once

#include "NetworkGraph.h"
#include <vector>

using namespace std;

class BFS
{
private:
    const NetworkGraph& graph;

public:
    BFS(const NetworkGraph& graph);

    vector<int> findRoute(int sourceRouterId, int destinationRouterId);
};
