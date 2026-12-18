
#pragma once

#include <string>

using namespace std;

class Router
{
private:
    int routerId;
    string routerName;

public:
    Router(int id, const string& name);

    int getId() const;

    const string& getName() const;

    void setName(const string& name);
};
