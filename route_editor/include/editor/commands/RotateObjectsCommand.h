#ifndef EDITOR_COMMANDS_ROTATE_OBJECTS_COMMAND_H
#define EDITOR_COMMANDS_ROTATE_OBJECTS_COMMAND_H

#include "editor/RouteObjects.h"
#include "editor/commands/TransformObjectsCommand.h"

#include <vsg/maths/vec3.h>

#include <memory>

struct EditorContext;

class RotateObjectsCommand : public TransformObjectsCommand
{
public:
    static std::unique_ptr<RotateObjectsCommand> create(
        EditorContext &editor_ctx,
        const RouteObjects &objects,
        const vsg::dvec3 &pivot,
        const vsg::dvec3 &axis,
        double radians
    );

    virtual ~RotateObjectsCommand() override;

    virtual void execute() override;
    virtual void update_description() override;

private:
    vsg::dvec3 pivot;
    vsg::dvec3 axis;
    double radians;

private:
    RotateObjectsCommand(
        EditorContext &editor_ctx,
        const RouteObjects &objects,
        const vsg::dvec3 &pivot,
        const vsg::dvec3 &axis,
        double radians
    );

    RotateObjectsCommand(const RotateObjectsCommand &) = delete;
    RotateObjectsCommand &operator=(const RotateObjectsCommand &) = delete;
};

#endif // EDITOR_COMMANDS_ROTATE_OBJECTS_COMMAND_H
