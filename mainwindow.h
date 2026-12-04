#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QDateEdit>
#include <QCheckBox>

#include "models.h"
#include "csvstorage.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    // Переключение роли (Покупатель / Администратор)
    void onRoleChanged(int index);

    // Покупатель: Каталог и Корзина
    void onSearchProduct(const QString &text);
    void onAddToCart();
    void onClearCart();
    void onPlaceOrder();

    // Покупатель: Проверка заказов
    void onSearchMyOrders();

    // Администратор: Управление товарами
    void onAdminProductSelected();
    void onAddProduct();
    void onUpdateProduct();
    void onToggleProductActive();

    // Администратор: Управление заказами и Отчет
    void onChangeOrderStatus();
    void onGenerateReport();

private:
    CsvStorage m_storage;
    QList<Product> m_products;
    QList<Order> m_orders;
    QList<OrderItem> m_cart;

    // Основные элементы окна
    QComboBox *m_roleCombo;
    QTabWidget *m_tabs;
    QWidget *m_adminTab;

    // Виджеты вкладки "Каталог"
    QLineEdit *m_searchProductEdit;
    QTableWidget *m_catalogTable;
    QSpinBox *m_buyQtySpin;
    QPushButton *m_addToCartBtn;

    // Виджеты вкладки "Корзина"
    QTableWidget *m_cartTable;
    QLabel *m_cartTotalLabel;
    QLineEdit *m_customerNameEdit;
    QLineEdit *m_customerPhoneEdit;
    QLineEdit *m_customerAddressEdit;

    // Виджеты вкладки "Мои заказы"
    QLineEdit *m_searchOrderEdit;
    QTableWidget *m_myOrdersTable;

    // Виджеты вкладки "Администратор"
    QTableWidget *m_adminProductsTable;
    QLineEdit *m_adminProdNameEdit;
    QDoubleSpinBox *m_adminProdPriceSpin;
    QSpinBox *m_adminProdStockSpin;

    QTableWidget *m_adminOrdersTable;
    QComboBox *m_adminStatusCombo;

    QDateEdit *m_reportStartDate;
    QDateEdit *m_reportEndDate;
    QLabel *m_reportResultLabel;

    // Вспомогательные методы построения UI и обновления таблиц
    void setupUiLayout();
    void refreshCatalogTable();
    void refreshCartTable();
    void refreshAdminProductsTable();
    void refreshAdminOrdersTable();
    int getNextProductId() const;
    int getNextOrderId() const;
};

#endif // MAINWINDOW_H
