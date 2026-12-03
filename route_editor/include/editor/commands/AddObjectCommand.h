#ifndef EDITOR_COMMANDS_ADD_OBJECT_COMMAND_H
#define EDITOR_COMMANDS_ADD_OBJECT_COMMAND_H

#include "editor/RouteObjects.h"
#include "editor/commands/Command.h"

#include <vsg/core/ref_ptr.h>

#include <memory>

struct EditorContext;
class RouteObject;

class AddObjectCommand : public Command
{
public:
    static std::unique_ptr<AddObjectCommand> create(
        EditorContext &editor_ctx,
        const vsg::ref_ptr<RouteObject> &object
    );

    virtual ~AddObjectCommand() override;

    virtual void execute() override;
    virtual void undo() override;
    virtual void update_description() override;

private:
    const vsg::ref_ptr<RouteObject> object_to_add;
    const RouteObjects objects_to_deselect;

private:
    AddObjectCommand(
        EditorContext &editor_ctx,
        const vsg::ref_ptr<RouteObject> &object
    );

    AddObjectCommand(const AddObjectCommand &) = delete;
    AddObjectCommand &operator=(const AddObjectCommand &) = delete;
};

#endif // EDITOR_COMMANDS_ADD_OBJECT_COMMAND_H
