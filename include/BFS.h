#pragma once
#include <utility>
#include "NetworkGraph.h"
#include <vector>
#include<unordered_map>
using namespace std;

class BFS{
    private:
    const NetworkGraph& graph;
    public:
    BFS(const NetworkGraph& graph);
    vector<int>findRoute(int sourceRouterId, int destinationRouterId);
};