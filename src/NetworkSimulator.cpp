
#include "NetworkSimulator.h"
#include "BFS.h"
#include "Dijkstra.h"

using namespace std;

NetworkSimulator::NetworkSimulator()
{
    // Create routers
    graph.addRouter(101);
    graph.addRouter(102);
    graph.addRouter(103);
    graph.addRouter(104);
    graph.addRouter(105);

    // Create network connections
    graph.addConnection(101, 102, 5);
    graph.addConnection(102, 103, 8);
    graph.addConnection(101, 103, 20);
    graph.addConnection(103, 104, 3);
}

void NetworkSimulator::displayTopology() const
{
    graph.displayGraph();
}

vector<int> NetworkSimulator::findMinimumHopRoute(
    int sourceId, int destinationId)
{
    BFS bfs(graph);
    return bfs.findRoute(sourceId, destinationId);
}

vector<int> NetworkSimulator::findMinimumLatencyRoute(
    int sourceId, int destinationId)
{
    Dijkstra dijkstra(graph);
    return dijkstra.findRoute(sourceId, destinationId);
}

void NetworkSimulator::disableConnection(int sourceId, int destinationId)
{
    graph.disableConnection(sourceId, destinationId);
}
