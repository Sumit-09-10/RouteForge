
#include <iostream>
#include <stdexcept>
#include <vector>

#include "Router.h"
#include "NetworkGraph.h"
#include "BFS.h"
#include "Dijkstra.h"

using namespace std;

void displayRoute(const vector<int>& route)
{
    if (route.empty())
    {
        cout << "No route found";
        return;
    }

    for (size_t i = 0; i < route.size(); i++)
    {
        cout << route[i];

        if (i != route.size() - 1)
        {
            cout << " -> ";
        }
    }
}

int main()
{
    cout << "====================================\n";
    cout << "          ROUTEFORGE\n";
    cout << "     Network Routing Simulator\n";
    cout << "====================================\n";

    // ================= ROUTER TESTING =================

    cout << "\n===== ROUTER TESTING =====\n";

    Router router1(101, "Router_A");

    cout << "Router ID: " << router1.getId() << endl;
    cout << "Router Name: " << router1.getName() << endl;

    router1.setName("Router_B");

    cout << "Updated Name: " << router1.getName() << endl;

    try
    {
        Router invalidRouter(-1, "Invalid_Router");
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Router Test: " << e.what() << endl;
    }

    // ================= NETWORK GRAPH =================

    cout << "\n===== NETWORK GRAPH TESTING =====\n";

    NetworkGraph graph;

    graph.add_Router(101);
    graph.add_Router(102);
    graph.add_Router(103);
    graph.add_Router(104);
    graph.add_Router(105);

    graph.addConnection(101, 102, 5);
    graph.addConnection(102, 103, 8);
    graph.addConnection(101, 103, 20);
    graph.addConnection(103, 104, 3);

    cout << "\nNetwork Topology:\n";
    graph.displayGraph();

    // ================= GRAPH VALIDATION =================

    cout << "\n===== GRAPH VALIDATION =====\n";

    try
    {
        graph.addConnection(101, 102, 10);
    }
    catch (const invalid_argument& e)
    {
        cout << "Duplicate Connection: " << e.what() << endl;
    }

    try
    {
        graph.addConnection(101, 101, 10);
    }
    catch (const invalid_argument& e)
    {
        cout << "Self Connection: " << e.what() << endl;
    }

    try
    {
        graph.addConnection(101, 999, 10);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Router: " << e.what() << endl;
    }

    try
    {
        graph.addConnection(101, 105, -5);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Latency: " << e.what() << endl;
    }

    // ================= BFS TESTING =================

    cout << "\n===== BFS: MINIMUM-HOP ROUTING =====\n";

    BFS bfs(graph);

    vector<int> bfsRoute = bfs.findRoute(101, 104);

    cout << "Route (101 -> 104): ";
    displayRoute(bfsRoute);
    cout << endl;

    cout << "Route (102 -> 102): ";
    displayRoute(bfs.findRoute(102, 102));
    cout << endl;

    cout << "Route (101 -> 105): ";
    displayRoute(bfs.findRoute(101, 105));
    cout << endl;

    // ================= DIJKSTRA TESTING =================

    cout << "\n===== DIJKSTRA: MINIMUM-LATENCY ROUTING =====\n";

    Dijkstra dijkstra(graph);

    vector<int> dijkstraRoute = dijkstra.findRoute(101, 104);

    cout << "Route (101 -> 104): ";
    displayRoute(dijkstraRoute);
    cout << endl;

    cout << "Route (102 -> 102): ";
    displayRoute(dijkstra.findRoute(102, 102));
    cout << endl;

    cout << "Route (101 -> 105): ";
    displayRoute(dijkstra.findRoute(101, 105));
    cout << endl;

    // ================= ROUTING COMPARISON =================

    cout << "\n===== BFS VS DIJKSTRA COMPARISON =====\n";

    cout << "BFS Route: ";
    displayRoute(bfsRoute);
    cout << endl;

    cout << "Dijkstra Route: ";
    displayRoute(dijkstraRoute);
    cout << endl;

    cout << "\nBFS finds the route with minimum hops.\n";
    cout << "Dijkstra finds the route with minimum total latency.\n";

    // ================= INVALID ROUTE TEST =================

    cout << "\n===== INVALID ROUTE TESTING =====\n";

    try
    {
        dijkstra.findRoute(101, 999);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Destination: " << e.what() << endl;
    }

    cout << "\n====================================\n";
    cout << "       ROUTEFORGE EXECUTION END\n";
    cout << "====================================\n";

    return 0;
}
