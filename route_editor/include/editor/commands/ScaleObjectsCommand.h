#ifndef EDITOR_COMMANDS_SCALE_OBJECTS_COMMAND_H
#define EDITOR_COMMANDS_SCALE_OBJECTS_COMMAND_H

#include "editor/RouteObjects.h"
#include "editor/commands/TransformObjectsCommand.h"

#include <vsg/maths/vec3.h>

#include <memory>

struct EditorContext;

class ScaleObjectsCommand : public TransformObjectsCommand
{
public:
    static std::unique_ptr<ScaleObjectsCommand> create(
        EditorContext &editor_ctx,
        const RouteObjects &objects,
        const vsg::dvec3 &pivot,
        const vsg::dvec3 &scale
    );

    virtual ~ScaleObjectsCommand() override;

    virtual void execute() override;
    virtual void update_description() override;

private:
    vsg::dvec3 pivot;
    vsg::dvec3 scale;

private:
    ScaleObjectsCommand(
        EditorContext &editor_ctx,
        const RouteObjects &objects,
        const vsg::dvec3 &pivot,
        const vsg::dvec3 &scale
    );

    ScaleObjectsCommand(const ScaleObjectsCommand &) = delete;
    ScaleObjectsCommand &operator=(const ScaleObjectsCommand &) = delete;
};

#endif // EDITOR_COMMANDS_SCALE_OBJECTS_COMMAND_H
