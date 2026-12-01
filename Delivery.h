#ifndef DELIVERY_H
#define DELIVERY_H

#include <string>
#include <memory>
#include <unordered_map>

class Order;

class Delivery {
public:
    virtual ~Delivery() = default;
    virtual double getCost(const Order& order) const = 0;
    virtual std::string getEstimatedTime() const = 0;
    virtual bool isAvailable(const Order& order) const = 0;
    virtual std::string getName() const = 0;
};

class CourierDelivery : public Delivery {
public:
    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
};

class PickupDelivery : public Delivery {
public:
    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
};

class PostDelivery : public Delivery {
public:
    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
};

class DeliveryProxy : public Delivery {
private:
    std::shared_ptr<Delivery> realDelivery_;
    std::string allowedRegion_;
    mutable std::unordered_map<std::string, double> costCache_;

public:
    DeliveryProxy(std::shared_ptr<Delivery> realDelivery, const std::string& allowedRegion = "Россия");
    double getCost(const Order& order) const override;
    std::string getEstimatedTime() const override;
    bool isAvailable(const Order& order) const override;
    std::string getName() const override;
};

#endif

