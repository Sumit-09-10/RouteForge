
#include <stdexcept>
#include <iostream>
#include <vector>

#include "Router.h"
#include "NetworkGraph.h"
#include "BFS.h"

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
    cout << "           ROUTEFORGE          \n";
    cout << "   Network Routing Simulator   \n";

    // ================= ROUTER TESTING =================

    cout << "\n===== ROUTER TESTING =====\n";

    Router router1(101, "Router_A");

    cout << "\nInitial Router Details:\n";
    cout << "Router ID: " << router1.getId() << endl;
    cout << "Router Name: " << router1.getName() << endl;

    cout << "\nUpdating Router Name...\n";

    router1.setName("Router_B");

    cout << "Updated Router Details:\n";
    cout << "Router ID: " << router1.getId() << endl;
    cout << "Router Name: " << router1.getName() << endl;

    cout << "\nTesting Invalid Router ID...\n";

    try
    {
        Router invalidRouter(-1, "Invalid_Router");
    }
    catch (const invalid_argument& e)
    {
        cout << "Error: " << e.what() << endl;
    }

    // ================= NETWORK GRAPH TESTING =================

    cout << "\n===== NETWORK GRAPH TESTING =====\n";

    NetworkGraph graph;

    graph.add_Router(101);
    graph.add_Router(102);
    graph.add_Router(103);
    graph.add_Router(104);
    graph.add_Router(105);

    cout << "\n===== ROUTER EXISTENCE CHECK =====\n";

    for (int id = 101; id <= 105; id++)
    {
        cout << "Router " << id << ": "
             << (graph.hasRouter(id) ? "EXISTS" : "MISSING")
             << endl;
    }

    // Add connections

    graph.addConnection(101, 102, 5);
    graph.addConnection(102, 103, 8);
    graph.addConnection(101, 103, 20);
    graph.addConnection(103, 104, 3);

    // Duplicate connection test

    try
    {
        graph.addConnection(101, 102, 10);
    }
    catch (const invalid_argument& e)
    {
        cout << "Duplicate Connection Test: " << e.what() << endl;
    }

    // Self-connection test

    try
    {
        graph.addConnection(101, 101, 10);
    }
    catch (const invalid_argument& e)
    {
        cout << "Self Connection Test: " << e.what() << endl;
    }

    // Non-existing router test

    try
    {
        graph.addConnection(101, 999, 10);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Router Test: " << e.what() << endl;
    }

    // Negative latency test
    // 101-105 does not already exist.

    try
    {
        graph.addConnection(101, 105, -5);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Latency Test: " << e.what() << endl;
    }

    cout << "\n===== NETWORK GRAPH DISPLAY =====\n";

    graph.displayGraph();

    // ================= BFS TESTING =================

    cout << "\n===== BFS ROUTE FINDING TESTING =====\n";

    BFS bfs(graph);

    vector<int> route1 = bfs.findRoute(101, 104);
    vector<int> route2 = bfs.findRoute(102, 102);
    vector<int> route3 = bfs.findRoute(104, 101);
    vector<int> route4 = bfs.findRoute(101, 105);

    cout << "\nRoute 1 (101 -> 104): ";
    displayRoute(route1);
    cout << endl;

    cout << "Route 2 (102 -> 102): ";
    displayRoute(route2);
    cout << endl;

    cout << "Route 3 (104 -> 101): ";
    displayRoute(route3);
    cout << endl;

    cout << "Route 4 (101 -> 105): ";
    displayRoute(route4);
    cout << endl;

    // Invalid destination test

    cout << "\nInvalid Destination Test (101 -> 999): ";

    try
    {
        vector<int> invalidRoute = bfs.findRoute(101, 999);
        displayRoute(invalidRoute);
    }
    catch (const invalid_argument& e)
    {
        cout << "Error: " << e.what();
    }

    cout << endl;

    return 0;
}
