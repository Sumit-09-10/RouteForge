#pragma once
#include <utility>
#include<vector>
#include<unordered_map>
using namespace std;
class NetworkGraph

{
private:
    unordered_map<int, vector<pair<int, int>>> adjacencyList;
public:
    void add_Router(int routerId);
    void addConnection(int sourceId, int destinationId, int latency);
    void displayGraph() const;
    bool hasRouter(int routerId)const;
    const vector<pair<int,int>>& getNeighbors(int routerId)const;
};