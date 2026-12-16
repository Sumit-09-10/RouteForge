#include <stdexcept>
#include "Router.h"
#include "NetworkGraph.h"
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


    cout << "\n===== NETWORK GRAPH TESTING =====\n";
    NetworkGraph graph;
    graph.add_Router(101);
    graph.add_Router(102);
    graph.add_Router(103);
    graph.addConnection(101,102,5);
    graph.addConnection(102,103,8);
    
    try{
        graph.addConnection(101,102,10);
    }
    catch (const invalid_argument& e){
        cout << "Error: " << e.what() << endl;
    }  
    

    try{
        graph.addConnection(101,101,10);
    }
    catch (const invalid_argument& e){
        cout << "Error: " << e.what() << endl;
    }  


    try{
        graph.addConnection(101,999,10);
    }
    catch (const invalid_argument& e){
        cout << "Error: " << e.what() << endl;
    }   
    
    
    try{
        graph.addConnection(101,103,-5);
    }
    catch (const invalid_argument& e)
    {
        cout << "Error: " << e.what() << endl;
    }

    cout<<"======Display Graph===== "<<endl;
    graph.displayGraph();
    return 0;
}
