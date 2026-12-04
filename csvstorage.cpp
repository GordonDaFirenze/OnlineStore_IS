#include "csvstorage.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QStringList>

CsvStorage::CsvStorage(const QString &dataDir)
    : m_dataDir(dataDir)
{
    m_productsFile = m_dataDir + "/products.csv";
    m_ordersFile = m_dataDir + "/orders.csv";
    m_orderItemsFile = m_dataDir + "/order_items.csv";
}

void CsvStorage::initStorage()
{
    QDir dir;
    if (!dir.exists(m_dataDir)) {
        dir.mkpath(m_dataDir);
    }

    // Проверка и создание файла товаров
    if (!QFile::exists(m_productsFile)) {
        QFile file(m_productsFile);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");
            out << "ID;Name;Price;Stock;IsActive\n";
            file.close();
            seedInitialProducts(); // Добавляем пару товаров для теста
        }
    }

    // Проверка и создание файла заказов
    if (!QFile::exists(m_ordersFile)) {
        QFile file(m_ordersFile);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");
            out << "OrderID;Date;Status;TotalSum;FullName;Phone;Address\n";
            file.close();
        }
    }

    // Проверка и создание файла состава заказов
    if (!QFile::exists(m_orderItemsFile)) {
        QFile file(m_orderItemsFile);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");
            out << "OrderID;ProductID;ProductName;Quantity;PriceAtOrder\n";
            file.close();
        }
    }
}

void CsvStorage::createBackup(const QString &filePath)
{
    if (QFile::exists(filePath)) {
        QString backupPath = filePath + ".bak";
        if (QFile::exists(backupPath)) {
            QFile::remove(backupPath);
        }
        QFile::copy(filePath, backupPath);
    }
}

void CsvStorage::seedInitialProducts()
{
    QList<Product> initial;

    // Актуальные и ожидающие поставки товары (из основного прайса)
    initial.append({1, "Открытый компьютерный стенд для материнских плат формата ATX/mATX", 1910.0, 1, true});
    initial.append({2, "Бэкплейт для видеокарты Asus GTX1060/70 Dual (белый, без рисунка)", 712.0, 4, true});
    initial.append({3, "Бэкплейт для видеокарты Palit GTX1060 Dual (белый, без рисунка)", 685.0, 0, true});
    initial.append({4, "Бэкплейт для видеокарты Gigabyte GTX1080Ti Gaming / Turbo (белый, с надписью)", 712.0, 4, true});
    initial.append({5, "Бэкплейт для видеокарты Palit GTX1660Ti Dual OC (белый, без рисунка)", 685.0, 1, true});
    initial.append({6, "Бэкплейт для видеокарты PowerColor RX6600 Fighter (черный, с рисунком)", 700.0, 2, true});
    initial.append({7, "Бэкплейт для видеокарты PowerColor RX6600 Fighter (белый, с рисунком)", 700.0, 1, true});
    initial.append({8, "Бэкплейт для видеокарты Asus GTX1060/70 Dual (белый, сакура)", 819.0, 1, true});
    initial.append({9, "Бэкплейт для видеокарты Gainward P106-100 (черный, с рисунком)", 1200.0, 0, true});
    initial.append({10, "Бэкплейт для видеокарты Palit GTX1660Ti Dual OC (черный, с рисунком)", 1200.0, 0, true});
    initial.append({11, "Бэкплейт для видеокарты MSI GTX1060 Armor OCV1 (белый, с рисунком и вырезами)", 1200.0, 0, true});
    initial.append({12, "Бэкплейт для видеокарты MSI GTX1060 3-6GT OCV1 (белый, с рисунком и вырезами)", 1200.0, 0, true});
    initial.append({13, "Бэкплейт для видеокарты Palit GTX1660Ti Dual OC (черный, с рисунком и вырезами)", 700.0, 2, true});
    initial.append({14, "Бэкплейт для видеокарты Palit GTX1660Ti Dual OC (белый, сакура)", 733.0, 3, true});
    initial.append({15, "Бэкплейт для видеокарты Palit GTX1660 Ti/Super StormX (черный, с рисунком, удлиненный)", 727.0, 1, true});
    initial.append({16, "Бэкплейт для видеокарты Palit RTX2060-2070 GamingPro OC (черный, с надписью)", 700.0, 0, true});
    initial.append({17, "Бэкплейт для видеокарты Palit GTX1060 Dual (белый, сакура)", 1250.0, 0, true});
    initial.append({18, "Бэкплейт для видеокарты Palit GTX1650 Super StormX OC (черный, с рисунком, удлиненный)", 700.0, 1, true});
    initial.append({19, "Бэкплейт для видеокарты Gigabyte GTX1080Ti Gaming / Turbo (черный, с надписью)", 729.0, 1, true});
    initial.append({20, "Бэкплейт для видеокарты MSI GTX1070-1080 Armor OC (белый, с рисунком и вырезами)", 1400.0, 0, true});
    initial.append({21, "Бэкплейт для видеокарты Zotac RTX3060 Destroyer GE HA (черный, с рисунком, удлиненный)", 1200.0, 0, true});
    initial.append({22, "Бэкплейт для видеокарты Palit RTX5050 StormX (черный, без рисунка, удлиненный)", 1150.0, 0, true});
    initial.append({23, "Бэкплейт для видеокарты KFA2 GTX1650 EX 1-Click OC (белый, сакура, удлиненный)", 733.0, 0, true});
    initial.append({24, "Бэкплейт для видеокарты Gigabyte GTX1070 WindForce (белый, без рисунка)", 1150.0, 0, true});
    initial.append({25, "Бэкплейт для видеокарты Zotac Gaming GTX1660 TwinFan (белый, без рисунка)", 685.0, 1, true});
    initial.append({26, "Бэкплейт для видеокарты MSI RTX2070 Ventus 8GB (белый, с рисунком)", 1200.0, 0, true});
    initial.append({27, "Бэкплейт для видеокарты PowerColor RX6600 Fighter (белый, без рисунка)", 685.0, 1, true});
    initial.append({28, "Бэкплейт для видеокарты Gigabyte GTX1080Ti Gaming / Turbo (белый, с рисунком)", 1200.0, 0, true});
    initial.append({29, "Бэкплейт для видеокарты PowerColor RX6600 Fighter (белый, сакура)", 733.0, 2, true});
    initial.append({30, "Бэкплейт для видеокарты MSI RX570 Armor OC (черный, с рисунком)", 700.0, 0, true});
    initial.append({31, "Бэкплейт для видеокарты Asus GTX1060-1070-1080-1080Ti Turbo (белый, с рисунком)", 712.0, 1, true});
    initial.append({32, "Бэкплейт для видеокарты Palit GTX1660Ti Dual OC (черный, без рисунка)", 685.0, 2, true});
    initial.append({33, "Бэкплейт для видеокарты MSI RX5700 XT Mech (белый, с рисунком)", 700.0, 0, true});
    initial.append({34, "Бэкплейт для видеокарты Palit GTX1660 Ti/Super StormX (белый, без рисунка)", 700.0, 0, true});

    // Архивные товары (отображаются у администратора со статусом «Снят с продажи»)
    initial.append({35, "Бэкплейт для видеокарты MSI GTX1060 Armor OCV1 (черный, с вырезами)", 1200.0, 0, false});
    initial.append({36, "Бэкплейт для видеокарты Palit GTX1070Ti Dual (на заказ)", 1300.0, 0, false});
    initial.append({37, "Бэкплейт для видеокарты Palit GTX1070Ti Dual (черный, с рисунком)", 743.0, 0, false});
    initial.append({38, "Бэкплейт для видеокарты Palit GTX1070Ti Dual (белый, с рисунком)", 1250.0, 0, false});
    initial.append({39, "Бэкплейт для видеокарты Gigabyte GTX650Ti (черный, с рисунком и перфорацией)", 1200.0, 0, false});
    initial.append({40, "Бэкплейт для видеокарты Sapphire RX590 Nitro+ SpecialEdition OC (белый, с рисунком и вырезами)", 1400.0, 0, false});
    initial.append({41, "Бэкплейт для видеокарты Palit GTX1660Ti StormX (белый, с рисунком и вырезами)", 1200.0, 0, false});
    initial.append({42, "Бэкплейт для видеокарты Sinotex Ninja GTX750 (черный, без рисунка)", 1150.0, 0, false});
    initial.append({43, "Бэкплейт для видеокарты MSI GTX1660 Super Ventus XS OC (белый, с рисунком)", 1400.0, 0, false});
    initial.append({44, "Бэкплейт для видеокарты Palit GTX1070Ti Dual (черный, с рисунком DBH)", 1250.0, 0, false});
    initial.append({45, "Бэкплейт для видеокарты Palit GTX1060 Dual (черный, с рисунком)", 1300.0, 0, false});
    initial.append({46, "Бэкплейт для видеокарты Asus GTX1060/70 Dual (черный, сакура)", 1300.0, 0, false});
    initial.append({47, "Бэкплейт для видеокарты MSI RTX3050 Ventus 2X / 2X E (белый, без рисунка)", 773.0, 0, false});
    initial.append({48, "Бэкплейт для видеокарты Palit GTX1660 Ti/Super StormX (Черный, MB Edition, удлиненный)", 711.0, 0, false});

    saveProducts(initial);
}

QList<Product> CsvStorage::loadProducts()
{
    QList<Product> list;
    QFile file(m_productsFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return list;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");

    if (!in.atEnd()) in.readLine(); // Пропускаем заголовок

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(';');
        if (parts.size() >= 5) {
            Product p;
            p.id = parts[0].toInt();
            p.name = parts[1];
            p.price = parts[2].toDouble();
            p.stock = parts[3].toInt();
            p.isActive = (parts[4].toInt() == 1);
            list.append(p);
        }
    }
    file.close();
    return list;
}

bool CsvStorage::saveProducts(const QList<Product> &products)
{
    createBackup(m_productsFile);

    QFile file(m_productsFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << "ID;Name;Price;Stock;IsActive\n";

    for (int i = 0; i < products.size(); ++i) {
        const Product &p = products[i];
        out << p.id << ";"
            << QString(p.name).replace(";", ",") << ";"
            << p.price << ";"
            << p.stock << ";"
            << (p.isActive ? 1 : 0) << "\n";
    }
    file.close();
    return true;
}

QList<Order> CsvStorage::loadOrders()
{
    QList<Order> orders;
    QFile file(m_ordersFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return orders;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");
    if (!in.atEnd()) in.readLine(); // Пропускаем заголовок

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(';');
        if (parts.size() >= 7) {
            Order o;
            o.id = parts[0].toInt();
            o.date = parts[1];
            o.status = parts[2];
            o.totalSum = parts[3].toDouble();
            o.fullName = parts[4];
            o.phone = parts[5];
            o.address = parts[6];
            orders.append(o);
        }
    }
    file.close();

    // Подгружаем состав каждого заказа из order_items.csv
    QFile itemsFile(m_orderItemsFile);
    if (itemsFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream inItems(&itemsFile);
        inItems.setCodec("UTF-8");
        if (!inItems.atEnd()) inItems.readLine();

        while (!inItems.atEnd()) {
            QString line = inItems.readLine().trimmed();
            if (line.isEmpty()) continue;

            QStringList parts = line.split(';');
            if (parts.size() >= 5) {
                OrderItem item;
                item.orderId = parts[0].toInt();
                item.productId = parts[1].toInt();
                item.productName = parts[2];
                item.quantity = parts[3].toInt();
                item.priceAtOrder = parts[4].toDouble();

                for (int i = 0; i < orders.size(); ++i) {
                    if (orders[i].id == item.orderId) {
                        orders[i].items.append(item);
                        break;
                    }
                }
            }
        }
        itemsFile.close();
    }

    return orders;
}

bool CsvStorage::saveOrders(const QList<Order> &orders)
{
    createBackup(m_ordersFile);
    createBackup(m_orderItemsFile);

    QFile file(m_ordersFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << "OrderID;Date;Status;TotalSum;FullName;Phone;Address\n";

    QFile itemsFile(m_orderItemsFile);
    if (!itemsFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.close();
        return false;
    }

    QTextStream outItems(&itemsFile);
    outItems.setCodec("UTF-8");
    outItems << "OrderID;ProductID;ProductName;Quantity;PriceAtOrder\n";

    for (int i = 0; i < orders.size(); ++i) {
        const Order &o = orders[i];
        out << o.id << ";"
            << o.date << ";"
            << o.status << ";"
            << o.totalSum << ";"
            << QString(o.fullName).replace(";", ",") << ";"
            << QString(o.phone).replace(";", ",") << ";"
            << QString(o.address).replace(";", ",") << "\n";

        for (int j = 0; j < o.items.size(); ++j) {
            const OrderItem &item = o.items[j];
            outItems << o.id << ";"
                     << item.productId << ";"
                     << QString(item.productName).replace(";", ",") << ";"
                     << item.quantity << ";"
                     << item.priceAtOrder << "\n";
        }
    }

    file.close();
    itemsFile.close();
    return true;
}
