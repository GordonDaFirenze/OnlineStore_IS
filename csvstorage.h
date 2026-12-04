#ifndef CSVSTORAGE_H
#define CSVSTORAGE_H

#include <QString>
#include <QList>
#include "models.h"

class CsvStorage
{
public:
    explicit CsvStorage(const QString &dataDir = "data");

    // Инициализация файлов (создает папку и файлы с заголовками, если их нет)
    void initStorage();

    // Работа с товарами
    QList<Product> loadProducts();
    bool saveProducts(const QList<Product> &products);

    // Работа с заказами
    QList<Order> loadOrders();
    bool saveOrders(const QList<Order> &orders);

private:
    QString m_dataDir;
    QString m_productsFile;
    QString m_ordersFile;
    QString m_orderItemsFile;

    // Создание резервной копии (.bak) перед записью (Пункт 4.3.1 ТЗ)
    void createBackup(const QString &filePath);
    // Заполнение стартовыми товарами для демонстрации
    void seedInitialProducts();
};

#endif // CSVSTORAGE_H
