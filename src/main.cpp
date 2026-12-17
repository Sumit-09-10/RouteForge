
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
    cout << "          ROUTEFORGE"<<endl;
    cout << "     Network Routing Simulator"<<endl;
    


    cout << "===== ROUTER TESTING ====="<<endl;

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


    cout << "===== NETWORK GRAPH TESTING ====="<<endl;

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

    cout << "Network Topology:<<endl";
    graph.displayGraph();


    cout << "===== GRAPH VALIDATION ====="<<endl;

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


    cout << "===== BFS: MINIMUM-HOP ROUTING ====="<<endl;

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


    cout << "===== DIJKSTRA: MINIMUM-LATENCY ROUTING ====="<<endl;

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


    cout << "  BFS VS DIJKSTRA COMPARISON ";

    cout << "BFS Route: ";
    displayRoute(bfsRoute);
    cout << endl;

    cout << "Dijkstra Route: ";
    displayRoute(dijkstraRoute);
    cout << endl;

    cout << "\nBFS finds the route with minimum hops."<<endl;
    cout << "Dijkstra finds the route with minimum total latency."<<endl;


    cout << "     INVALID ROUTE TESTING "<<endl;

    try
    {
        dijkstra.findRoute(101, 999);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Destination: " << e.what() << endl;
    }

    cout << "       ROUTEFORGE EXECUTION END  "<<endl;

    return 0;
}
