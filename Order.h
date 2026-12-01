#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include "Attributes.h"
#include "Observer.h"
#include "Delivery.h"
#include "Discount.h"

struct OrderItem {
    int productId;
    std::string name;
    Price unitPrice;
    Quantity quantity;
    Weight unitWeight;

    OrderItem(int id, const std::string& n, const Price& p, const Quantity& q, const Weight& w)
        : productId(id), name(n), unitPrice(p), quantity(q), unitWeight(w) {}

    int getTotalPrice() const { return unitPrice.getValue() * quantity.getValue(); }
    double getTotalWeight() const { return unitWeight.getValue() * quantity.getValue(); }
};

class Order : public IObservable {
private:
    int id_;
    std::string customer_;
    std::string region_;
    std::vector<OrderItem> items_;
    OrderStatus status_;
    std::shared_ptr<Delivery> delivery_;
    std::vector<std::unique_ptr<Discount>> discounts_;
    Price totalPrice_;
    Price paidAmount_;
    bool isPaid_;
    double bonusBalance_;
    bool freeDelivery_;

    void recalculateTotal();

public:
    Order(int id, const std::string& customer, const std::string& region = "Россия");

    void addItem(const OrderItem& item);
    void removeItem(int productId);

    double getTotalWeight() const;
    Price getTotalPrice() const;
    void setTotalPrice(const Price& newPrice);

    void markPaid();
    bool isPaid() const;
    Price getPaidAmount() const;

    void setStatus(OrderStatus newStatus);
    OrderStatus getStatus() const;

    int getId() const;
    std::string getCustomer() const;
    std::string getRegion() const;
    const std::vector<OrderItem>& getItems() const;

    void applyDiscount(const Discount& discount);
    void setDelivery(std::shared_ptr<Delivery> delivery);
    std::shared_ptr<Delivery> getDelivery() const;

    void addBonus(double bonus);
    double getBonus() const;
    void setFreeDelivery(bool isFree);
    Price getDeliveryCost() const;

    Order& operator+(const Discount& discount);
    Order& operator+(const OrderItem& item);
    Order& operator-(int productId);
    Order& operator*(int quantityMultiplier);

    friend std::ostream& operator<<(std::ostream& os, const Order& order);
};

Order& operator<<(std::shared_ptr<Delivery> delivery, Order& order);

#endif

