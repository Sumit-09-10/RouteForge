
#include "Router.h"
#include <iostream>
using namespace std;

int main()
{
    cout << "           ROUTEFORGE          \n";
    cout << "   Network Routing Simulator   \n";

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

    return 0;
}
