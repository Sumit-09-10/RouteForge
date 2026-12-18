
#include "Router.h"

#include <stdexcept>

Router::Router(int id, const string& name)
    : routerId(id), routerName(name)
{
    if (id <= 0)
    {
        throw invalid_argument("Router ID must be positive.");
    }
}

int Router::getId() const
{
    return routerId;
}

const string& Router::getName() const
{
    return routerName;
}

void Router::setName(const string& name)
{
    routerName = name;
}
