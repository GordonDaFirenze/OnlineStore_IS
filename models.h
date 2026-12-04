#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QList>

// Модель товара (Пункт 4.3.1 ТЗ)
struct Product {
    int id;
    QString name;
    double price;
    int stock;        // Остаток на складе
    bool isActive;    // true - в продаже, false - снят с продажи
};

// Позиция в корзине или заказе
struct OrderItem {
    int orderId;
    int productId;
    QString productName; // Для удобного отображения в интерфейсе
    int quantity;
    double priceAtOrder;
};

// Модель заказа (Пункт 4.3.1 ТЗ)
struct Order {
    int id;
    QString date;     // Формат YYYY-MM-DD
    QString status;   // "Новый", "В обработке", "Отправлен", "Доставлен"
    double totalSum;
    QString fullName;
    QString phone;
    QString address;
    QList<OrderItem> items;
};

#endif // MODELS_H
