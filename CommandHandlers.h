#ifndef COMMAND_HANDLERS_H
#define COMMAND_HANDLERS_H

#include <string>
#include <vector>
#include <memory>
#include "Commands.h"

class CommandHandler {
protected:
    std::shared_ptr<CommandHandler> next_;

public:
    virtual ~CommandHandler() = default;
    void setNext(std::shared_ptr<CommandHandler> next);
    virtual std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) = 0;
};

class WarehouseCommandHandler : public CommandHandler {
public:
    std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) override;
};

class OrderCommandHandler : public CommandHandler {
public:
    std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) override;
};

class StatusAndInfoCommandHandler : public CommandHandler {
public:
    std::unique_ptr<ICommand> handle(const std::vector<std::string>& tokens) override;
};

class CommandParser {
private:
    std::shared_ptr<CommandHandler> chain_;

public:
    CommandParser();
    std::unique_ptr<ICommand> parse(const std::string& line) const;
};

#endif
