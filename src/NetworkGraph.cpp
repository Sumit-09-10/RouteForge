#include "NetworkGraph.h"
#include <stdexcept>
#include <iostream>
using namespace std;
void NetworkGraph::add_Router(int routerId){
    if(routerId<=0){
        throw invalid_argument("Invalid Router ID");
    }
    adjacencyList.emplace(routerId, vector<pair<int, int>>());
}
void NetworkGraph::addConnection(int sourceId, int destinationId, int latency){
    if(adjacencyList.find(sourceId) == adjacencyList.end() || adjacencyList.find(destinationId) == adjacencyList.end()){
        throw invalid_argument("One or both routers do not exist");
    }

    for (const auto& connection : adjacencyList[sourceId]){
        if (connection.first == destinationId){
            throw invalid_argument("Connection already exists.");
        }
    }

    for (const auto& connection : adjacencyList[destinationId]){
        if (connection.first == sourceId){
            throw invalid_argument("Connection already exists.");
        }
    }

    if(latency<=0){
        throw invalid_argument("Invalid Latency value");
    }

    if (sourceId == destinationId){
    throw invalid_argument("A router cannot connect to itself.");
    }

    adjacencyList[sourceId].push_back({destinationId, latency});
    adjacencyList[destinationId].push_back({sourceId, latency});
}

void NetworkGraph::displayGraph() const{
    for(const auto& router : adjacencyList){
        cout<<"Router"<<" "<<router.first<<": ";
        for(const auto& connection : router.second){
            cout<<" -> Router"<<" "<<connection.first<<" (Latency: "<<connection.second<<")";
        }
        cout<<endl;
    }
}

bool NetworkGraph::hasRouter(int routerId)const{
    return adjacencyList.find(routerId) !=adjacencyList.end();
}
const vector<pair<int,int>>& NetworkGraph::getNeighbors(int routerId)const{
    auto it = adjacencyList.find(routerId);
    if(it == adjacencyList.end()){
        throw invalid_argument("Router does not exist");
    }
    return it->second;
}