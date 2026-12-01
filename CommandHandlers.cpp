#include "CommandHandlers.h"
#include <sstream>
#include <stdexcept>

void CommandHandler::setNext(std::shared_ptr<CommandHandler> next) {
    next_ = next;
}

std::unique_ptr<ICommand> WarehouseCommandHandler::handle(const std::vector<std::string>& tokens) {
    const std::string& cmd = tokens[0];

    if (cmd == "add_product") {
        if (tokens.size() < 6) throw std::invalid_argument("Формат: add_product <тип> <название> <цена> <кол-во> <вес>");
        return std::make_unique<AddProductCommand>(
            tokens[1], tokens[2], std::stoi(tokens[3]), std::stoi(tokens[4]), std::stod(tokens[5])
        );
    }
    if (cmd == "set_price") {
        if (tokens.size() < 3) throw std::invalid_argument("Формат: set_price <id_товара> <новая_цена>");
        return std::make_unique<ChangePriceCommand>(std::stoi(tokens[1]), std::stoi(tokens[2]));
    }
    if (cmd == "change_qty") {
        if (tokens.size() < 3) throw std::invalid_argument("Формат: change_qty <id_товара> <изменение>");
        return std::make_unique<ChangeQuantityCommand>(std::stoi(tokens[1]), std::stoi(tokens[2]));
    }
    if (cmd == "remove_product") {
        if (tokens.size() < 2) throw std::invalid_argument("Формат: remove_product <id_товара>");
        return std::make_unique<RemoveProductCommand>(std::stoi(tokens[1]));
    }
    if (cmd == "transfer_product") {
        if (tokens.size() < 2) throw std::invalid_argument("Формат: transfer_product <id_товара>");
        return std::make_unique<TransferProductCommand>(std::stoi(tokens[1]));
    }
    if (cmd == "warehouse") {
        bool sec = (tokens.size() >= 2 && tokens[1] == "secondary");
        return std::make_unique<ShowWarehouseCommand>(sec);
    }
    if (cmd == "search") {
        if (tokens.size() < 3) throw std::invalid_argument("Формат: search <category|price> <значение>");
        return std::make_unique<SearchProductsCommand>(tokens[1], tokens[2]);
    }

    if (next_) return next_->handle(tokens);
    return nullptr;
}

std::unique_ptr<ICommand> OrderCommandHandler::handle(const std::vector<std::string>& tokens) {
    const std::string& cmd = tokens[0];

    if (cmd == "create_order") {
        if (tokens.size() < 4) throw std::invalid_argument("Формат: create_order <клиент> <регион> <id:кол-во> ...");
        std::string customer = tokens[1];
        std::string region = tokens[2];
        std::vector<std::pair<int, int>> items;

        for (size_t i = 3; i < tokens.size(); ++i) {
            size_t pos = tokens[i].find(':');
            if (pos == std::string::npos) {
                throw std::invalid_argument("Позиция должна быть в формате id:кол-во (например 1:2)");
            }
            int id = std::stoi(tokens[i].substr(0, pos));
            int qty = std::stoi(tokens[i].substr(pos + 1));
            items.push_back({id, qty});
        }
        return std::make_unique<CreateOrderCommand>(customer, items, region);
    }
    if (cmd == "add_item") {
        if (tokens.size() < 4) throw std::invalid_argument("Формат: add_item <id_заказа> <id_товара> <кол-во>");
        return std::make_unique<AddOrderItemCommand>(std::stoi(tokens[1]), std::stoi(tokens[2]), std::stoi(tokens[3]));
    }
    if (cmd == "remove_item") {
        if (tokens.size() < 3) throw std::invalid_argument("Формат: remove_item <id_заказа> <id_товара>");
        return std::make_unique<RemoveOrderItemCommand>(std::stoi(tokens[1]), std::stoi(tokens[2]));
    }
    if (cmd == "discount") {
        if (tokens.size() < 3) throw std::invalid_argument("Формат: discount <id_заказа> <percent|cashback|freedelivery|gift> [параметр]");
        std::string param = (tokens.size() >= 4) ? tokens[3] : "";
        return std::make_unique<ApplyDiscountCommand>(std::stoi(tokens[1]), tokens[2], param);
    }
    if (cmd == "delivery") {
        if (tokens.size() < 3) throw std::invalid_argument("Формат: delivery <id_заказа> <courier|pickup|post> [регион]");
        std::string region = (tokens.size() >= 4) ? tokens[3] : "Россия";
        return std::make_unique<SelectDeliveryCommand>(std::stoi(tokens[1]), tokens[2], region);
    }

    if (next_) return next_->handle(tokens);
    return nullptr;
}

std::unique_ptr<ICommand> StatusAndInfoCommandHandler::handle(const std::vector<std::string>& tokens) {
    const std::string& cmd = tokens[0];

    if (cmd == "pay" || cmd == "ship" || cmd == "deliver" || cmd == "cancel") {
        if (tokens.size() < 2) throw std::invalid_argument("Формат: " + cmd + " <id_заказа>");
        return std::make_unique<OrderStatusCommand>(std::stoi(tokens[1]), cmd);
    }
    if (cmd == "order") {
        if (tokens.size() < 2) throw std::invalid_argument("Формат: order <id_заказа>");
        return std::make_unique<ShowOrdersCommand>(std::stoi(tokens[1]));
    }
    if (cmd == "orders") {
        return std::make_unique<ShowOrdersCommand>(-1);
    }
    if (cmd == "stats") {
        return std::make_unique<ShowStatsCommand>();
    }

    if (cmd == "help") {
        return std::make_unique<HelpCommand>();
    }

    if (next_) return next_->handle(tokens);
    return nullptr;
}

CommandParser::CommandParser() {
    auto h1 = std::make_shared<WarehouseCommandHandler>();
    auto h2 = std::make_shared<OrderCommandHandler>();
    auto h3 = std::make_shared<StatusAndInfoCommandHandler>();
    h1->setNext(h2);
    h2->setNext(h3);
    chain_ = h1;
}

std::unique_ptr<ICommand> CommandParser::parse(const std::string& line) const {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) {
        tokens.push_back(word);
    }
    if (tokens.empty()) return nullptr;

    auto cmd = chain_->handle(tokens);
    if (!cmd) {
        throw std::invalid_argument("Неизвестная команда: " + tokens[0] + ". Введите help для списка команд.");
    }
    return cmd;
}
