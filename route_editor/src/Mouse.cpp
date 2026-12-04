#include "editor/Mouse.h"

#include <vsg/ui/PointerEvent.h>
#include <vsg/ui/ScrollWheelEvent.h>

Mouse::~Mouse() = default;

void Mouse::apply(vsg::ButtonPressEvent &buttonPress)
{
    if (buttonPress.handled)
    {
        return;
    }

    button_mask = buttonPress.mask;
}

void Mouse::apply(vsg::ButtonReleaseEvent &buttonRelease)
{
    if (buttonRelease.handled)
    {
        return;
    }

    button_mask = buttonRelease.mask;
}

void Mouse::apply(vsg::MoveEvent &moveEvent)
{
    if (moveEvent.handled)
    {
        return;
    }

    static int prev_x = moveEvent.x;
    static int prev_y = moveEvent.y;

    x = moveEvent.x;
    y = moveEvent.y;

    delta_x = x - prev_x;
    delta_y = y - prev_y;

    prev_x = x;
    prev_y = y;
}

void Mouse::apply(vsg::ScrollWheelEvent &scrollWheel)
{
    if (scrollWheel.handled)
    {
        return;
    }

    scroll = scrollWheel.delta.y;
}

vsg::ButtonMask Mouse::get_button_mask() const
{
    return button_mask;
}

bool Mouse::is_lmb_pressed() const
{
    return button_mask & vsg::BUTTON_MASK_1;
}

bool Mouse::is_mmb_pressed() const
{
    return button_mask & vsg::BUTTON_MASK_2;
}

bool Mouse::is_rmb_pressed() const
{
    return button_mask & vsg::BUTTON_MASK_3;
}

int Mouse::get_x() const
{
    return x;
}

int Mouse::get_y() const
{
    return y;
}

int Mouse::get_delta_x() const
{
    return delta_x;
}

int Mouse::get_delta_y() const
{
    return delta_y;
}

float Mouse::get_scroll() const
{
    return scroll;
}
