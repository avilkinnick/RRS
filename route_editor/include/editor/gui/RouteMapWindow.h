#ifndef EDITOR_GUI_ROUTE_MAP_WINDOW_H
#define EDITOR_GUI_ROUTE_MAP_WINDOW_H

#include <vsgImGui/imgui.h>

class EditorContext;

class RouteMapWindow
{
public:
    explicit RouteMapWindow(EditorContext &editor_ctx,
                            ImGuiWindowFlags window_flags = 0);
    void show() const;

private:
    bool &show_route_map;
};

#endif // EDITOR_GUI_ROUTE_MAP_WINDOW_H
