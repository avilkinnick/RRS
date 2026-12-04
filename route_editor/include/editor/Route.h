#ifndef EDITOR_ROUTE_H
#define EDITOR_ROUTE_H

#include <vsg/core/Inherit.h>
#include <vsg/core/ref_ptr.h>
#include <vsg/nodes/PagedLOD.h>
#include <vsg/nodes/Switch.h>

#include <map>
#include <string>
#include <string_view>

struct EditorContext;

class Route : public vsg::Inherit<vsg::Switch, Route>
{
private:
    using PagedLods = std::map<std::string_view, vsg::ref_ptr<vsg::PagedLOD>>;

public:
    std::string route_dir;

public:
    Route(EditorContext& editor_ctx);

    void load();

    PagedLods& get_paged_lods()
    {
        return paged_lods;
    }

private:
    bool load_stations_conf();
    bool load_waypoints_conf();

    void load_static_objects();
    bool load_topology();

private:
    EditorContext& editor_ctx;
    PagedLods paged_lods;
};

#endif // EDITOR_ROUTE_H
