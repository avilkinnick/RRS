#ifndef EDITOR_COMMANDS_TRANSLATE_OBJECTS_COMMAND_H
#define EDITOR_COMMANDS_TRANSLATE_OBJECTS_COMMAND_H

#include "editor/RouteObjects.h"
#include "editor/commands/TransformObjectsCommand.h"

#include <vsg/maths/vec3.h>

#include <memory>

struct EditorContext;

class TranslateObjectsCommand : public TransformObjectsCommand
{
public:
    static std::unique_ptr<TranslateObjectsCommand> create(
        EditorContext &editor_ctx,
        const RouteObjects &objects,
        const vsg::dvec3 &translation
    );

    virtual ~TranslateObjectsCommand() override;

    virtual void execute() override;
    virtual void update_description() override;

private:
    vsg::dvec3 translation_;

private:
    TranslateObjectsCommand(
        EditorContext &editor_ctx,
        const RouteObjects &objects,
        const vsg::dvec3 &translation
    );
};

#endif // EDITOR_COMMANDS_TRANSLATE_OBJECTS_COMMAND_H
