#include "editor/gui/RouteMapWindow.h"

#include "editor/EditorContext.h"
#include "editor/settings/GuiSettings.h"

#include <vsgImGui/imgui.h>

RouteMapWindow::RouteMapWindow(EditorContext &editor_ctx,
                               ImGuiWindowFlags window_flags)
    : show_route_map(editor_ctx.gui_settings.show_route_map)
{
}
