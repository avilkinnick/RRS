#ifndef EDITOR_COMMANDS_DELETE_OBJECTS_COMMAND_H
#define EDITOR_COMMANDS_DELETE_OBJECTS_COMMAND_H

#include "editor/RouteObjects.h"
#include "editor/commands/Command.h"

#include <memory>

struct EditorContext;

class DeleteObjectsCommand : public Command
{
public:
    static std::unique_ptr<DeleteObjectsCommand> create(
        EditorContext &editor_ctx
    );

    virtual ~DeleteObjectsCommand() override = default;

    virtual void execute() override;
    virtual void undo() override;
    virtual void update_description() override;

private:
    const RouteObjects objects;

private:
    explicit DeleteObjectsCommand(EditorContext &editor_ctx);
    DeleteObjectsCommand(const DeleteObjectsCommand &) = delete;
    DeleteObjectsCommand &operator=(const DeleteObjectsCommand &) = delete;
};

#endif // EDITOR_COMMANDS_DELETE_OBJECTS_COMMAND_H
