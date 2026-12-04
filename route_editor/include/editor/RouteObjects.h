#ifndef EDITOR_ROUTE_OBJECTS_H
#define EDITOR_ROUTE_OBJECTS_H

#include <vsg/core/ref_ptr.h>

#include <list>

class RouteObject;

using RouteObjects = std::list<vsg::ref_ptr<RouteObject>>;
using RouteObjectsIterator = RouteObjects::iterator;

#endif // EDITOR_ROUTE_OBJECTS_H
