#include "Order.h"
#include "LoggingProxy.h"
#include <ctime>
#include <stdexcept>

Order::Order(int id, const std::string& customer, const std::string& region)
    : id_(id), customer_(customer), region_(region), status_(OrderStatus::Pending),
      totalPrice_(0), paidAmount_(0), isPaid_(false), bonusBalance_(0.0), freeDelivery_(false) {}

void Order::recalculateTotal() {
    if (isPaid_) return;
    int sum = 0;
    for (const auto& item : items_) {
        sum += item.getTotalPrice();
    }
    totalPrice_ = Price(sum);
    bonusBalance_ = 0.0;
    freeDelivery_ = false;

    for (const auto& d : discounts_) {
        d->apply(*this);
    }
}

void Order::addItem(const OrderItem& item) {
    if (isPaid_) throw std::runtime_error("Нельзя менять оплаченный заказ!");
    items_.push_back(item);
    LoggingProxy::log(LogSource::ORDER, "В заказ #" + std::to_string(id_) + " добавлен товар: " + item.name);
    recalculateTotal();
}

void Order::removeItem(int productId) {
    if (isPaid_) throw std::runtime_error("Нельзя менять оплаченный заказ!");
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if (it->productId == productId) {
            LoggingProxy::log(LogSource::ORDER, "Из заказа #" + std::to_string(id_) + " удалён товар: " + it->name);
            items_.erase(it);
            recalculateTotal();
            return;
        }
    }
    throw std::runtime_error("Товар с таким ID не найден в заказе!");
}

double Order::getTotalWeight() const {
    double weight = 0.0;
    for (const auto& item : items_) weight += item.getTotalWeight();
    return weight;
}

Price Order::getTotalPrice() const { return totalPrice_; }
void Order::setTotalPrice(const Price& newPrice) { totalPrice_ = newPrice; }

void Order::markPaid() {
    if (isPaid_) return;
    paidAmount_ = Price(totalPrice_.getValue() + getDeliveryCost().getValue());
    isPaid_ = true;
    setStatus(OrderStatus::Paid);
}

bool Order::isPaid() const { return isPaid_; }
Price Order::getPaidAmount() const { return paidAmount_; }

void Order::setStatus(OrderStatus newStatus) {
    if (status_ == newStatus) return;
    OrderStatus oldStatus = status_;
    status_ = newStatus;

    std::time_t now = std::time(nullptr);
    char buf[16];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", std::localtime(&now));

    LoggingProxy::log(LogSource::ORDER, "Статус заказа #" + std::to_string(id_) + ": " +
                      statusToString(oldStatus) + " -> " + statusToString(newStatus));
    notify(OrderEvent(id_, oldStatus, newStatus, buf));
}

OrderStatus Order::getStatus() const { return status_; }
int Order::getId() const { return id_; }
std::string Order::getCustomer() const { return customer_; }
std::string Order::getRegion() const { return region_; }
const std::vector<OrderItem>& Order::getItems() const { return items_; }

void Order::applyDiscount(const Discount& discount) {
    if (isPaid_) throw std::runtime_error("Нельзя применить скидку к оплаченному заказу!");
    discounts_.push_back(discount.clone());
    discount.apply(*this);
}

void Order::setDelivery(std::shared_ptr<Delivery> delivery) {
    if (!delivery) throw std::invalid_argument("Доставка не задана!");
    if (!delivery->isAvailable(*this)) throw std::runtime_error("Способ доставки недоступен!");
    delivery_ = delivery;
    LoggingProxy::log(LogSource::ORDER, "Для заказа #" + std::to_string(id_) + " выбрана доставка: " + delivery_->getName());
}

std::shared_ptr<Delivery> Order::getDelivery() const { return delivery_; }
void Order::addBonus(double bonus) { bonusBalance_ += bonus; }
double Order::getBonus() const { return bonusBalance_; }
void Order::setFreeDelivery(bool isFree) { freeDelivery_ = isFree; }

Price Order::getDeliveryCost() const {
    if (!delivery_ || freeDelivery_) return Price(0);
    return Price(static_cast<int>(delivery_->getCost(*this)));
}

Order& Order::operator+(const Discount& discount) {
    applyDiscount(discount);
    return *this;
}

Order& Order::operator+(const OrderItem& item) {
    addItem(item);
    return *this;
}

Order& Order::operator-(int productId) {
    removeItem(productId);
    return *this;
}

Order& Order::operator*(int quantityMultiplier) {
    if (quantityMultiplier <= 0) throw std::invalid_argument("Множитель должен быть > 0");
    for (auto& item : items_) {
        int currentQty = item.quantity.getValue();
        item.quantity.change(currentQty * (quantityMultiplier - 1));
    }
    recalculateTotal();
    return *this;
}

Order& operator<<(std::shared_ptr<Delivery> delivery, Order& order) {
    order.setDelivery(delivery);
    return order;
}

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "Заказ #" << order.id_ << " (Клиент: " << order.customer_ << ", Регион: " << order.region_ << ")\n";
    os << "Статус: " << statusToString(order.status_) << " | Вес: " << order.getTotalWeight() << " кг\n";
    for (const auto& item : order.items_) {
        os << "  - [ID " << item.productId << "] " << item.name << " x" << item.quantity.getValue()
           << " по " << item.unitPrice.getValue() << " руб. = " << item.getTotalPrice() << " руб.\n";
    }
    os << "Доставка: " << (order.delivery_ ? order.delivery_->getName() : "Нет")
       << " (" << order.getDeliveryCost().getValue() << " руб.)\n";
    if (order.isPaid_) {
        os << "Оплаченная сумма (зафиксирована): " << order.paidAmount_.getValue() << " руб.\n";
    } else {
        os << "Итого с учётом скидок: " << order.totalPrice_.getValue() << " руб. (к оплате с доставкой: "
           << (order.totalPrice_.getValue() + order.getDeliveryCost().getValue()) << " руб.)\n";
    }
    if (order.bonusBalance_ > 0) os << "Бонусы: " << order.bonusBalance_ << "\n";
    return os;
}

