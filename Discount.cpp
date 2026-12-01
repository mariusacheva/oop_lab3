#include "Discount.h"
#include "Order.h"
#include "LoggingProxy.h"

PercentDiscount::PercentDiscount(double percent) : percent_(percent) {}
void PercentDiscount::apply(Order& order) const {
    int current = order.getTotalPrice().getValue();
    int updated = static_cast<int>(current * (1.0 - percent_ / 100.0));
    order.setTotalPrice(Price(updated));
    LoggingProxy::log(LogSource::DISCOUNT, "Применена скидка " + std::to_string(static_cast<int>(percent_)) + "%");
}
std::unique_ptr<Discount> PercentDiscount::clone() const { return std::make_unique<PercentDiscount>(*this); }

CashbackDiscount::CashbackDiscount(double percent) : percent_(percent) {}
void CashbackDiscount::apply(Order& order) const {
    double bonus = order.getTotalPrice().getValue() * (percent_ / 100.0);
    order.addBonus(bonus);
    LoggingProxy::log(LogSource::DISCOUNT, "Начислен кэшбэк: " + std::to_string(bonus));
}
std::unique_ptr<Discount> CashbackDiscount::clone() const { return std::make_unique<CashbackDiscount>(*this); }

void FreeDeliveryDiscount::apply(Order& order) const {
    order.setFreeDelivery(true);
    LoggingProxy::log(LogSource::DISCOUNT, "Активирована бесплатная доставка");
}
std::unique_ptr<Discount> FreeDeliveryDiscount::clone() const { return std::make_unique<FreeDeliveryDiscount>(*this); }

GiftDiscount::GiftDiscount(const std::string& giftName) : giftName_(giftName) {}
void GiftDiscount::apply(Order& order) const {
    for (const auto& item : order.getItems()) {
        if (item.name == giftName_) return;
    }
    order.addItem(OrderItem(0, giftName_, Price(0), Quantity(1), Weight(0.1)));
    LoggingProxy::log(LogSource::DISCOUNT, "Добавлен подарок: " + giftName_);
}
std::unique_ptr<Discount> GiftDiscount::clone() const { return std::make_unique<GiftDiscount>(*this); }
