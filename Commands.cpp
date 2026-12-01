#include "Commands.h"
#include <iostream>
#include <stdexcept>

AddProductCommand::AddProductCommand(const std::string& category, const std::string& name, int price, int quantity, double weight)
    : category_(category), name_(name), price_(price), quantity_(quantity), weight_(weight) {}

void AddProductCommand::execute(ShopFacade& facade) {
    int id = facade.addProduct(category_, name_, price_, quantity_, weight_);
    std::cout << "Товар успешно добавлен с ID " << id << "\n";
}

ChangePriceCommand::ChangePriceCommand(int productId, int newPrice)
    : productId_(productId), newPrice_(newPrice) {}

void ChangePriceCommand::execute(ShopFacade& facade) {
    facade.changePrice(productId_, newPrice_);
}

ChangeQuantityCommand::ChangeQuantityCommand(int productId, int delta)
    : productId_(productId), delta_(delta) {}

void ChangeQuantityCommand::execute(ShopFacade& facade) {
    facade.changeQuantity(productId_, delta_);
}

RemoveProductCommand::RemoveProductCommand(int productId) : productId_(productId) {}

void RemoveProductCommand::execute(ShopFacade& facade) {
    facade.removeProduct(productId_);
}

TransferProductCommand::TransferProductCommand(int productId) : productId_(productId) {}

void TransferProductCommand::execute(ShopFacade& facade) {
    facade.transferProduct(productId_);
}

ShowWarehouseCommand::ShowWarehouseCommand(bool secondary) : secondary_(secondary) {}

void ShowWarehouseCommand::execute(ShopFacade& facade) {
    facade.printWarehouse(secondary_);
}

SearchProductsCommand::SearchProductsCommand(const std::string& mode, const std::string& value)
    : mode_(mode), value_(value) {}

void SearchProductsCommand::execute(ShopFacade& facade) {
    if (mode_ == "category") {
        facade.searchProductsByCategory(value_);
    } else if (mode_ == "price") {
        facade.searchProductsByMaxPrice(std::stoi(value_));
    } else {
        throw std::invalid_argument("Неизвестный режим поиска (используйте category или price)");
    }
}

CreateOrderCommand::CreateOrderCommand(const std::string& customer, const std::vector<std::pair<int, int>>& items, const std::string& region)
    : customer_(customer), region_(region), items_(items) {}

void CreateOrderCommand::execute(ShopFacade& facade) {
    int id = facade.createOrder(customer_, items_, region_);
    std::cout << "Создан заказ #" << id << "\n";
}

AddOrderItemCommand::AddOrderItemCommand(int orderId, int productId, int quantity)
    : orderId_(orderId), productId_(productId), quantity_(quantity) {}

void AddOrderItemCommand::execute(ShopFacade& facade) {
    facade.addItemToOrder(orderId_, productId_, quantity_);
}

RemoveOrderItemCommand::RemoveOrderItemCommand(int orderId, int productId)
    : orderId_(orderId), productId_(productId) {}

void RemoveOrderItemCommand::execute(ShopFacade& facade) {
    facade.removeItemFromOrder(orderId_, productId_);
}

ApplyDiscountCommand::ApplyDiscountCommand(int orderId, const std::string& discountType, const std::string& param)
    : orderId_(orderId), discountType_(discountType), param_(param) {}

void ApplyDiscountCommand::execute(ShopFacade& facade) {
    if (discountType_ == "percent") {
        double p = param_.empty() ? 10.0 : std::stod(param_);
        facade.applyPercentDiscount(orderId_, p);
    } else if (discountType_ == "cashback") {
        double p = param_.empty() ? 5.0 : std::stod(param_);
        facade.applyCashbackDiscount(orderId_, p);
    } else if (discountType_ == "freedelivery") {
        facade.applyFreeDelivery(orderId_);
    } else if (discountType_ == "gift") {
        std::string gift = param_.empty() ? "Фирменная кружка" : param_;
        facade.applyGiftDiscount(orderId_, gift);
    } else {
        throw std::invalid_argument("Неизвестный тип акции: " + discountType_);
    }
}

SelectDeliveryCommand::SelectDeliveryCommand(int orderId, const std::string& deliveryType, const std::string& allowedRegion)
    : orderId_(orderId), deliveryType_(deliveryType), allowedRegion_(allowedRegion) {}

void SelectDeliveryCommand::execute(ShopFacade& facade) {
    facade.selectDelivery(orderId_, deliveryType_, allowedRegion_);
}

OrderStatusCommand::OrderStatusCommand(int orderId, const std::string& action)
    : orderId_(orderId), action_(action) {}

void OrderStatusCommand::execute(ShopFacade& facade) {
    if (action_ == "pay")          facade.payOrder(orderId_);
    else if (action_ == "ship")    facade.shipOrder(orderId_);
    else if (action_ == "deliver") facade.deliverOrder(orderId_);
    else if (action_ == "cancel")  facade.cancelOrder(orderId_);
    else throw std::invalid_argument("Неизвестное действие над заказом: " + action_);
}

ShowOrdersCommand::ShowOrdersCommand(int orderId) : orderId_(orderId) {}

void ShowOrdersCommand::execute(ShopFacade& facade) {
    if (orderId_ > 0) facade.printOrder(orderId_);
    else facade.printAllOrders();
}

void ShowStatsCommand::execute(ShopFacade& facade) {
    facade.printStats();
}

void HelpCommand::execute(ShopFacade& facade) {
    std::cout << "Доступные команды:\n"
              << "  add_product <тип> <название> <цена_руб> <кол-во_шт> <вес_кг>\n"
              << "  set_price <id> <цена_руб> | change_qty <id> <дельта_шт>\n"
              << "  remove_product <id> | transfer_product <id>\n"
              << "  warehouse [secondary] | search <category|price> <значение>\n"
              << "  create_order <клиент> <регион> <id:кол-во> ...\n"
              << "  add_item <заказ> <товар> <кол-во> | remove_item <заказ> <товар>\n"
              << "  discount <заказ> <percent|cashback|freedelivery|gift> [параметр]\n"
              << "  delivery <заказ> <courier|pickup|post> [регион]\n"
              << "  pay <заказ> | ship <заказ> | deliver <заказ> | cancel <заказ>\n"
              << "  order <заказ> | orders | stats | help | exit\n"
              << "Ошибки параметров и статусов обрабатываются через исключения.\n";
}
