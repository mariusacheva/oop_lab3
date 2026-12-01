#ifndef COMMANDS_H
#define COMMANDS_H

#include <string>
#include <vector>
#include "ShopFacade.h"

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute(ShopFacade& facade) = 0;
};

class AddProductCommand : public ICommand {
private:
    std::string category_;
    std::string name_;
    int price_;
    int quantity_;
    double weight_;
public:
    AddProductCommand(const std::string& category, const std::string& name, int price, int quantity, double weight);
    void execute(ShopFacade& facade) override;
};

class ChangePriceCommand : public ICommand {
private:
    int productId_;
    int newPrice_;
public:
    ChangePriceCommand(int productId, int newPrice);
    void execute(ShopFacade& facade) override;
};

class ChangeQuantityCommand : public ICommand {
private:
    int productId_;
    int delta_;
public:
    ChangeQuantityCommand(int productId, int delta);
    void execute(ShopFacade& facade) override;
};

class RemoveProductCommand : public ICommand {
private:
    int productId_;
public:
    RemoveProductCommand(int productId);
    void execute(ShopFacade& facade) override;
};

class TransferProductCommand : public ICommand {
private:
    int productId_;
public:
    TransferProductCommand(int productId);
    void execute(ShopFacade& facade) override;
};

class ShowWarehouseCommand : public ICommand {
private:
    bool secondary_;
public:
    ShowWarehouseCommand(bool secondary = false);
    void execute(ShopFacade& facade) override;
};

class SearchProductsCommand : public ICommand {
private:
    std::string mode_;
    std::string value_;
public:
    SearchProductsCommand(const std::string& mode, const std::string& value);
    void execute(ShopFacade& facade) override;
};

class CreateOrderCommand : public ICommand {
private:
    std::string customer_;
    std::string region_;
    std::vector<std::pair<int, int>> items_;
public:
    CreateOrderCommand(const std::string& customer, const std::vector<std::pair<int, int>>& items, const std::string& region = "Россия");
    void execute(ShopFacade& facade) override;
};

class AddOrderItemCommand : public ICommand {
private:
    int orderId_;
    int productId_;
    int quantity_;
public:
    AddOrderItemCommand(int orderId, int productId, int quantity);
    void execute(ShopFacade& facade) override;
};

class RemoveOrderItemCommand : public ICommand {
private:
    int orderId_;
    int productId_;
public:
    RemoveOrderItemCommand(int orderId, int productId);
    void execute(ShopFacade& facade) override;
};

class ApplyDiscountCommand : public ICommand {
private:
    int orderId_;
    std::string discountType_;
    std::string param_;
public:
    ApplyDiscountCommand(int orderId, const std::string& discountType, const std::string& param = "");
    void execute(ShopFacade& facade) override;
};

class SelectDeliveryCommand : public ICommand {
private:
    int orderId_;
    std::string deliveryType_;
    std::string allowedRegion_;
public:
    SelectDeliveryCommand(int orderId, const std::string& deliveryType, const std::string& allowedRegion = "Россия");
    void execute(ShopFacade& facade) override;
};

class OrderStatusCommand : public ICommand {
private:
    int orderId_;
    std::string action_;
public:
    OrderStatusCommand(int orderId, const std::string& action);
    void execute(ShopFacade& facade) override;
};

class ShowOrdersCommand : public ICommand {
private:
    int orderId_;
public:
    ShowOrdersCommand(int orderId = -1);
    void execute(ShopFacade& facade) override;
};

class ShowStatsCommand : public ICommand {
public:
    void execute(ShopFacade& facade) override;
};

class HelpCommand : public ICommand {
public:
    void execute(ShopFacade& facade) override;
};

#endif
