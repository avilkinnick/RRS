#ifndef EDITOR_MOUSE_H
#define EDITOR_MOUSE_H

#include <vsg/core/Inherit.h>
#include <vsg/core/Visitor.h>
#include <vsg/ui/PointerEvent.h>

namespace vsg
{

class ScrollWheelEvent;

}

class Mouse : public vsg::Inherit<vsg::Visitor, Mouse>
{
public:
    virtual ~Mouse();

    virtual void apply(vsg::ButtonPressEvent &buttonPress) override;
    virtual void apply(vsg::ButtonReleaseEvent &buttonRelease) override;
    virtual void apply(vsg::MoveEvent &moveEvent) override;
    virtual void apply(vsg::ScrollWheelEvent &scrollWheel) override;

    vsg::ButtonMask get_button_mask() const;
    bool is_lmb_pressed() const;
    bool is_mmb_pressed() const;
    bool is_rmb_pressed() const;
    int get_x() const;
    int get_y() const;
    int get_delta_x() const;
    int get_delta_y() const;
    float get_scroll() const;

private:
    vsg::ButtonMask button_mask;
    int x;
    int y;
    int delta_x;
    int delta_y;
    float scroll;
};

#endif // EDITOR_MOUSE_H
