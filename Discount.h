#ifndef DISCOUNT_H
#define DISCOUNT_H

#include <string>
#include <memory>

class Order;

class Discount {
public:
    virtual ~Discount() = default;
    virtual void apply(Order& order) const = 0;
    virtual std::unique_ptr<Discount> clone() const = 0;
};

class PercentDiscount : public Discount {
private:
    double percent_;
public:
    PercentDiscount(double percent = 10.0);
    void apply(Order& order) const override;
    std::unique_ptr<Discount> clone() const override;
};

class CashbackDiscount : public Discount {
private:
    double percent_;
public:
    CashbackDiscount(double percent = 5.0);
    void apply(Order& order) const override;
    std::unique_ptr<Discount> clone() const override;
};

class FreeDeliveryDiscount : public Discount {
public:
    void apply(Order& order) const override;
    std::unique_ptr<Discount> clone() const override;
};

class GiftDiscount : public Discount {
private:
    std::string giftName_;
public:
    GiftDiscount(const std::string& giftName = "Фирменная кружка");
    void apply(Order& order) const override;
    std::unique_ptr<Discount> clone() const override;
};

#endif
