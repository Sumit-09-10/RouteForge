
#include <iostream>
#include <vector>
#include <stdexcept>
#include "NetworkSimulator.h"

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
  
    cout << "          ROUTEFORGE\n";
    cout << "     Network Routing Simulator\n";


    NetworkSimulator simulator;

    cout << "\n       NETWORK TOPOLOGY \n";
    simulator.displayTopology();

    cout << "\n MINIMUM-HOP ROUTING (BFS) \n";

    vector<int> bfsRoute =
        simulator.findMinimumHopRoute(101, 104);

    cout << "Route: ";
    displayRoute(bfsRoute);
    cout << endl;

    cout << "\n MINIMUM-LATENCY ROUTING (DIJKSTRA) \n";

    vector<int> dijkstraRoute =
        simulator.findMinimumLatencyRoute(101, 104);

    cout << "Route: ";
    displayRoute(dijkstraRoute);
    cout << endl;

    cout << "\n NETWORK FAILURE SIMULATION \n";

    try
    {
        simulator.disableConnection(102, 103);

        cout << "Connection 102 - 103 disabled successfully.\n";
    }
    catch (const invalid_argument& e)
    {
        cout << "Error: " << e.what() << endl;
    }

    cout << "\n       UPDATED NETWORK TOPOLOGY \n";
    simulator.displayTopology();

    cout << "\n      ROUTE RECALCULATION \n";

    vector<int> updatedRoute =
        simulator.findMinimumLatencyRoute(101, 104);

    cout << "Updated Dijkstra Route: ";
    displayRoute(updatedRoute);
    cout << endl;


    cout << "\n       ROUTEFORGE EXECUTION END\n";
    


    cout << "\n     ERROR HANDLING TESTS \n";

    try
    {
        simulator.disableConnection(102, 103);
    }
    catch (const invalid_argument& e)
    {
        cout << "Repeated Link Failure: " << e.what() << endl;
    }

    try
    {
        simulator.disableConnection(101, 999);
    }
    catch (const invalid_argument& e)
    {
        cout << "Invalid Router Failure: " << e.what() << endl;
    }

    cout << "Disconnected Route (101 -> 105): ";

    displayRoute(simulator.findMinimumLatencyRoute(101, 105));
    cout << endl;

    cout << "\n       ROUTEFORGE EXECUTION END\n";

    return 0;
}

