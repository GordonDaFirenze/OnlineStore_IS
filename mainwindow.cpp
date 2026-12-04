#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_storage("data")
{
    setWindowTitle("Информационная система «Интернет-магазин»");
    resize(980, 660);

    // Инициализируем хранилище и загружаем данные из CSV
    m_storage.initStorage();
    m_products = m_storage.loadProducts();
    m_orders = m_storage.loadOrders();

    setupUiLayout();

    // Первичное заполнение таблиц
    refreshCatalogTable();
    refreshCartTable();
    refreshAdminProductsTable();
    refreshAdminOrdersTable();
    onRoleChanged(0); // По умолчанию режим Покупателя
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUiLayout()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // Верхняя панель выбора роли
    QHBoxLayout *topBar = new QHBoxLayout();
    QLabel *titleLabel = new QLabel("<b>Интернет-магазин (ИП Бут В.А.)</b>");
    titleLabel->setStyleSheet("font-size: 16px;");
    topBar->addWidget(titleLabel);
    topBar->addStretch();
    topBar->addWidget(new QLabel("Текущая роль:"));

    m_roleCombo = new QComboBox();
    m_roleCombo->addItem("Покупатель");
    m_roleCombo->addItem("Администратор");
    connect(m_roleCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(onRoleChanged(int)));
    topBar->addWidget(m_roleCombo);
    mainLayout->addLayout(topBar);

    // Вкладки
    m_tabs = new QTabWidget();
    mainLayout->addWidget(m_tabs);

    // ================= 1. ВКЛАДКА КАТАЛОГ =================
    QWidget *catalogTab = new QWidget();
    QVBoxLayout *catLayout = new QVBoxLayout(catalogTab);

    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->addWidget(new QLabel("Поиск товара:"));
    m_searchProductEdit = new QLineEdit();
    m_searchProductEdit->setPlaceholderText("Введите название товара...");
    connect(m_searchProductEdit, SIGNAL(textChanged(QString)), this, SLOT(onSearchProduct(QString)));
    searchLayout->addWidget(m_searchProductEdit);
    catLayout->addLayout(searchLayout);

    m_catalogTable = new QTableWidget();
    m_catalogTable->setColumnCount(4);
    m_catalogTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Название товара" << "Цена (руб.)" << "Остаток (шт.)");
    m_catalogTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_catalogTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_catalogTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    catLayout->addWidget(m_catalogTable);

    QHBoxLayout *buyBar = new QHBoxLayout();
    buyBar->addStretch();
    buyBar->addWidget(new QLabel("Количество:"));
    m_buyQtySpin = new QSpinBox();
    m_buyQtySpin->setRange(1, 100);
    buyBar->addWidget(m_buyQtySpin);

    m_addToCartBtn = new QPushButton("Добавить в корзину");
    m_addToCartBtn->setStyleSheet("padding: 6px 14px; font-weight: bold;");
    connect(m_addToCartBtn, SIGNAL(clicked()), this, SLOT(onAddToCart()));
    buyBar->addWidget(m_addToCartBtn);
    catLayout->addLayout(buyBar);

    m_tabs->addTab(catalogTab, "Каталог товаров");

    // ================= 2. ВКЛАДКА КОРЗИНА =================
    QWidget *cartTab = new QWidget();
    QVBoxLayout *cartLayout = new QVBoxLayout(cartTab);

    m_cartTable = new QTableWidget();
    m_cartTable->setColumnCount(4);
    m_cartTable->setHorizontalHeaderLabels(QStringList() << "Название" << "Цена (руб.)" << "Кол-во" << "Сумма (руб.)");
    m_cartTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cartLayout->addWidget(m_cartTable);

    QHBoxLayout *cartSummaryLayout = new QHBoxLayout();
    QPushButton *clearCartBtn = new QPushButton("Очистить корзину");
    connect(clearCartBtn, SIGNAL(clicked()), this, SLOT(onClearCart()));
    cartSummaryLayout->addWidget(clearCartBtn);
    cartSummaryLayout->addStretch();
    m_cartTotalLabel = new QLabel("<b>Итого: 0.00 руб.</b>");
    m_cartTotalLabel->setStyleSheet("font-size: 14px;");
    cartSummaryLayout->addWidget(m_cartTotalLabel);
    cartLayout->addLayout(cartSummaryLayout);

    QGroupBox *orderBox = new QGroupBox("Оформление заказа");
    QFormLayout *orderForm = new QFormLayout(orderBox);
    m_customerNameEdit = new QLineEdit();
    m_customerNameEdit->setPlaceholderText("Иванов Иван Иванович");
    m_customerPhoneEdit = new QLineEdit();
    m_customerPhoneEdit->setPlaceholderText("+7 (999) 123-45-67");
    m_customerAddressEdit = new QLineEdit();
    m_customerAddressEdit->setPlaceholderText("г. Москва, ул. Пушкина, д. 10, кв. 5");

    orderForm->addRow("ФИО получателя:", m_customerNameEdit);
    orderForm->addRow("Телефон:", m_customerPhoneEdit);
    orderForm->addRow("Адрес доставки:", m_customerAddressEdit);

    QPushButton *placeOrderBtn = new QPushButton("Оформить заказ");
    placeOrderBtn->setStyleSheet("padding: 8px; font-weight: bold; background-color: #2e7d32; color: white;");
    connect(placeOrderBtn, SIGNAL(clicked()), this, SLOT(onPlaceOrder()));
    orderForm->addRow(placeOrderBtn);

    cartLayout->addWidget(orderBox);
    m_tabs->addTab(cartTab, "Корзина (0)");

    // ================= 3. ВКЛАДКА МОИ ЗАКАЗЫ =================
    QWidget *myOrdersTab = new QWidget();
    QVBoxLayout *myOrdersLayout = new QVBoxLayout(myOrdersTab);

    QHBoxLayout *searchOrderBar = new QHBoxLayout();
    searchOrderBar->addWidget(new QLabel("Поиск по № заказа или ФИО:"));
    m_searchOrderEdit = new QLineEdit();
    searchOrderBar->addWidget(m_searchOrderEdit);
    QPushButton *searchOrderBtn = new QPushButton("Найти заказы");
    connect(searchOrderBtn, SIGNAL(clicked()), this, SLOT(onSearchMyOrders()));
    searchOrderBar->addWidget(searchOrderBtn);
    myOrdersLayout->addLayout(searchOrderBar);

    m_myOrdersTable = new QTableWidget();
    m_myOrdersTable->setColumnCount(6);
    m_myOrdersTable->setHorizontalHeaderLabels(QStringList() << "№ Заказа" << "Дата" << "Статус" << "Сумма (руб.)" << "ФИО" << "Состав заказа");
    m_myOrdersTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    m_myOrdersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    myOrdersLayout->addWidget(m_myOrdersTable);

    m_tabs->addTab(myOrdersTab, "Проверка статуса заказа");

    // ================= 4. ВКЛАДКА АДМИНИСТРАТОР =================
    m_adminTab = new QWidget();
    QVBoxLayout *adminLayout = new QVBoxLayout(m_adminTab);

    // Блок управления товарами
    QGroupBox *prodAdminGroup = new QGroupBox("Управление товарами");
    QVBoxLayout *prodAdminLayout = new QVBoxLayout(prodAdminGroup);

    m_adminProductsTable = new QTableWidget();
    m_adminProductsTable->setColumnCount(5);
    m_adminProductsTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Название" << "Цена" << "Остаток" << "Статус");
    m_adminProductsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_adminProductsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_adminProductsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    connect(m_adminProductsTable, SIGNAL(itemSelectionChanged()), this, SLOT(onAdminProductSelected()));
    prodAdminLayout->addWidget(m_adminProductsTable);

    QHBoxLayout *prodEditBar = new QHBoxLayout();
    m_adminProdNameEdit = new QLineEdit();
    m_adminProdNameEdit->setPlaceholderText("Название товара");
    m_adminProdPriceSpin = new QDoubleSpinBox();
    m_adminProdPriceSpin->setRange(1.0, 10000000.0);
    m_adminProdPriceSpin->setDecimals(2);
    m_adminProdPriceSpin->setSuffix(" руб.");
    m_adminProdStockSpin = new QSpinBox();
    m_adminProdStockSpin->setRange(0, 10000);
    m_adminProdStockSpin->setSuffix(" шт.");

    QPushButton *addProdBtn = new QPushButton("Добавить");
    QPushButton *updProdBtn = new QPushButton("Сохранить изменения");
    QPushButton *toggleProdBtn = new QPushButton("Снять/Вернуть в продажу");

    connect(addProdBtn, SIGNAL(clicked()), this, SLOT(onAddProduct()));
    connect(updProdBtn, SIGNAL(clicked()), this, SLOT(onUpdateProduct()));
    connect(toggleProdBtn, SIGNAL(clicked()), this, SLOT(onToggleProductActive()));

    prodEditBar->addWidget(m_adminProdNameEdit);
    prodEditBar->addWidget(m_adminProdPriceSpin);
    prodEditBar->addWidget(m_adminProdStockSpin);
    prodEditBar->addWidget(addProdBtn);
    prodEditBar->addWidget(updProdBtn);
    prodEditBar->addWidget(toggleProdBtn);
    prodAdminLayout->addLayout(prodEditBar);
    adminLayout->addWidget(prodAdminGroup);

    // Блок управления заказами
    QGroupBox *ordAdminGroup = new QGroupBox("Все заказы и отчетность");
    QVBoxLayout *ordAdminLayout = new QVBoxLayout(ordAdminGroup);

    m_adminOrdersTable = new QTableWidget();
    m_adminOrdersTable->setColumnCount(7);
    m_adminOrdersTable->setHorizontalHeaderLabels(QStringList() << "ID" << "Дата" << "Статус" << "Сумма" << "ФИО" << "Телефон" << "Адрес");
    m_adminOrdersTable->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Stretch);
    m_adminOrdersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_adminOrdersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ordAdminLayout->addWidget(m_adminOrdersTable);

    QHBoxLayout *ordActionsBar = new QHBoxLayout();
    ordActionsBar->addWidget(new QLabel("Новый статус:"));
    m_adminStatusCombo = new QComboBox();
    m_adminStatusCombo->addItems(QStringList() << "Новый" << "В обработке" << "Отправлен" << "Доставлен");
    ordActionsBar->addWidget(m_adminStatusCombo);

    QPushButton *changeStatusBtn = new QPushButton("Обновить статус заказа");
    connect(changeStatusBtn, SIGNAL(clicked()), this, SLOT(onChangeOrderStatus()));
    ordActionsBar->addWidget(changeStatusBtn);

    ordActionsBar->addStretch();
    ordActionsBar->addWidget(new QLabel("Отчет с:"));
    m_reportStartDate = new QDateEdit(QDate::currentDate().addMonths(-1));
    m_reportStartDate->setCalendarPopup(true);
    m_reportStartDate->setDisplayFormat("yyyy-MM-dd");
    ordActionsBar->addWidget(m_reportStartDate);
    ordActionsBar->addWidget(new QLabel("по:"));
    m_reportEndDate = new QDateEdit(QDate::currentDate());
    m_reportEndDate->setCalendarPopup(true);
    m_reportEndDate->setDisplayFormat("yyyy-MM-dd");
    ordActionsBar->addWidget(m_reportEndDate);
    QPushButton *reportBtn = new QPushButton("Сформировать отчет");
    connect(reportBtn, SIGNAL(clicked()), this, SLOT(onGenerateReport()));
    ordActionsBar->addWidget(reportBtn);
    m_reportResultLabel = new QLabel("Выручка: —");
    ordActionsBar->addWidget(m_reportResultLabel);
    ordAdminLayout->addLayout(ordActionsBar);
    adminLayout->addWidget(ordAdminGroup);
    m_tabs->addTab(m_adminTab, "Администратор");
    }
    void MainWindow::onRoleChanged(int index)
    {
    bool isAdmin = (index == 1);
    int adminIdx = m_tabs->indexOf(m_adminTab);
    if (isAdmin && adminIdx == -1) {
    m_tabs->addTab(m_adminTab, "Администратор");
    } else if (!isAdmin && adminIdx != -1) {
    m_tabs->removeTab(adminIdx);
    }
    }
    void MainWindow::refreshCatalogTable()
    {
    QString filter = m_searchProductEdit->text().trimmed();
    m_catalogTable->setRowCount(0);
    for (int i = 0; i < m_products.size(); ++i) {
    const Product &p = m_products[i];
    if (!p.isActive) continue; // Скрываем снятые с продажи
    if (!filter.isEmpty() && !p.name.contains(filter, Qt::CaseInsensitive)) continue;
    int row = m_catalogTable->rowCount();
    m_catalogTable->insertRow(row);
    m_catalogTable->setItem(row, 0, new QTableWidgetItem(QString::number(p.id)));
    m_catalogTable->setItem(row, 1, new QTableWidgetItem(p.name));
    m_catalogTable->setItem(row, 2, new QTableWidgetItem(QString::number(p.price, 'f', 2)));
    m_catalogTable->setItem(row, 3, new QTableWidgetItem(QString::number(p.stock)));
    }
    }
    void MainWindow::onSearchProduct(const QString &)
    {
    refreshCatalogTable();
    }
    void MainWindow::onAddToCart()
    {
    int row = m_catalogTable->currentRow();
    if (row < 0) {
    QMessageBox::warning(this, "Внимание", "Выберите товар из таблицы!");
    return;
    }
    int productId = m_catalogTable->item(row, 0)->text().toInt();
    int qty = m_buyQtySpin->value();
    // Ищем товар в списке
    int prodIdx = -1;
    for (int i = 0; i < m_products.size(); ++i) {
    if (m_products[i].id == productId) {
    prodIdx = i;
    break;
    }
    }
    if (prodIdx == -1) return;
    // Проверяем, сколько уже лежит в корзине
    int alreadyInCart = 0;
    int cartIdx = -1;
    for (int i = 0; i < m_cart.size(); ++i) {
    if (m_cart[i].productId == productId) {
    alreadyInCart = m_cart[i].quantity;
    cartIdx = i;
    break;
    }
    }
    if (alreadyInCart + qty > m_products[prodIdx].stock) {
    QMessageBox::warning(this, "Недостаточно товара",
    QString("На складе доступно только %1 шт. (в корзине уже %2 шт.).")
    .arg(m_products[prodIdx].stock).arg(alreadyInCart));
    return;
    }
    if (cartIdx != -1) {
    m_cart[cartIdx].quantity += qty;
    } else {
    OrderItem item;
    item.orderId = 0;
    item.productId = m_products[prodIdx].id;
    item.productName = m_products[prodIdx].name;
    item.quantity = qty;
    item.priceAtOrder = m_products[prodIdx].price;
    m_cart.append(item);
    }
    refreshCartTable();
    QMessageBox::information(this, "Корзина", "Товар добавлен в корзину!");
    }
    void MainWindow::refreshCartTable()
    {
    m_cartTable->setRowCount(0);
    double total = 0.0;
    int totalItems = 0;
    for (int i = 0; i < m_cart.size(); ++i) {
    const OrderItem &item = m_cart[i];
    double rowSum = item.priceAtOrder * item.quantity;
    total += rowSum;
    totalItems += item.quantity;
    int row = m_cartTable->rowCount();
    m_cartTable->insertRow(row);
    m_cartTable->setItem(row, 0, new QTableWidgetItem(item.productName));
    m_cartTable->setItem(row, 1, new QTableWidgetItem(QString::number(item.priceAtOrder, 'f', 2)));
    m_cartTable->setItem(row, 2, new QTableWidgetItem(QString::number(item.quantity)));
    m_cartTable->setItem(row, 3, new QTableWidgetItem(QString::number(rowSum, 'f', 2)));
    }
    m_cartTotalLabel->setText(QString("Итого: %1 руб.").arg(QString::number(total, 'f', 2)));
    m_tabs->setTabText(1, QString("Корзина (%1)").arg(totalItems));
    }
    void MainWindow::onClearCart()
    {
    m_cart.clear();
    refreshCartTable();
    }
    void MainWindow::onPlaceOrder()
    {
    if (m_cart.isEmpty()) {
    QMessageBox::warning(this, "Ошибка", "Корзина пуста!");
    return;
    }
    QString name = m_customerNameEdit->text().trimmed();
    QString phone = m_customerPhoneEdit->text().trimmed();
    QString address = m_customerAddressEdit->text().trimmed();
    if (name.isEmpty() || phone.isEmpty() || address.isEmpty()) {
    QMessageBox::warning(this, "Ошибка", "Заполните ФИО, телефон и адрес доставки!");
    return;
    }
    Order newOrder;
    newOrder.id = getNextOrderId();
    newOrder.date = QDate::currentDate().toString("yyyy-MM-dd");
    newOrder.status = "Новый";
    newOrder.fullName = name;
    newOrder.phone = phone;
    newOrder.address = address;
    double total = 0.0;
    for (int i = 0; i < m_cart.size(); ++i) {
    OrderItem item = m_cart[i];
    item.orderId = newOrder.id;
    total += item.priceAtOrder * item.quantity;
    newOrder.items.append(item);
    // Списываем товар со склада
    for (int j = 0; j < m_products.size(); ++j) {
    if (m_products[j].id == item.productId) {
    m_products[j].stock -= item.quantity;
    break;
    }
    }
    }
    newOrder.totalSum = total;
    m_orders.append(newOrder);
    m_storage.saveProducts(m_products);
    m_storage.saveOrders(m_orders);
    m_cart.clear();
    m_customerNameEdit->clear();
    m_customerPhoneEdit->clear();
    m_customerAddressEdit->clear();
    refreshCartTable();
    refreshCatalogTable();
    refreshAdminProductsTable();
    refreshAdminOrdersTable();
    QMessageBox::information(this, "Заказ оформлен",
    QString("Спасибо! Ваш заказ №%1 успешно оформлен.").arg(newOrder.id));
    }
    void MainWindow::onSearchMyOrders()
    {
    QString query = m_searchOrderEdit->text().trimmed();
    m_myOrdersTable->setRowCount(0);
    for (int i = 0; i < m_orders.size(); ++i) {
    const Order &o = m_orders[i];
    bool matchId = (QString::number(o.id) == query);
    bool matchName = (!query.isEmpty() && o.fullName.contains(query, Qt::CaseInsensitive));
    if (query.isEmpty() || matchId || matchName) {
    QStringList itemsDesc;
    for (int j = 0; j < o.items.size(); ++j) {
    itemsDesc << QString("%1 (%2 шт.)").arg(o.items[j].productName).arg(o.items[j].quantity);
    }
    int row = m_myOrdersTable->rowCount();
    m_myOrdersTable->insertRow(row);
    m_myOrdersTable->setItem(row, 0, new QTableWidgetItem(QString::number(o.id)));
    m_myOrdersTable->setItem(row, 1, new QTableWidgetItem(o.date));
    m_myOrdersTable->setItem(row, 2, new QTableWidgetItem(o.status));
    m_myOrdersTable->setItem(row, 3, new QTableWidgetItem(QString::number(o.totalSum, 'f', 2)));
    m_myOrdersTable->setItem(row, 4, new QTableWidgetItem(o.fullName));
    m_myOrdersTable->setItem(row, 5, new QTableWidgetItem(itemsDesc.join(", ")));
    }
    }
    }
    void MainWindow::refreshAdminProductsTable()
    {
    m_adminProductsTable->setRowCount(0);
    for (int i = 0; i < m_products.size(); ++i) {
    const Product &p = m_products[i];
    int row = m_adminProductsTable->rowCount();
    m_adminProductsTable->insertRow(row);
    m_adminProductsTable->setItem(row, 0, new QTableWidgetItem(QString::number(p.id)));
    m_adminProductsTable->setItem(row, 1, new QTableWidgetItem(p.name));
    m_adminProductsTable->setItem(row, 2, new QTableWidgetItem(QString::number(p.price, 'f', 2)));
    m_adminProductsTable->setItem(row, 3, new QTableWidgetItem(QString::number(p.stock)));
    m_adminProductsTable->setItem(row, 4, new QTableWidgetItem(p.isActive ? "В продаже" : "Снят с продажи"));
    }
    }
    void MainWindow::onAdminProductSelected()
    {
    int row = m_adminProductsTable->currentRow();
    if (row < 0) return;
    m_adminProdNameEdit->setText(m_adminProductsTable->item(row, 1)->text());
    m_adminProdPriceSpin->setValue(m_adminProductsTable->item(row, 2)->text().toDouble());
    m_adminProdStockSpin->setValue(m_adminProductsTable->item(row, 3)->text().toInt());
    }
    void MainWindow::onAddProduct()
    {
    QString name = m_adminProdNameEdit->text().trimmed();
    if (name.isEmpty()) {
    QMessageBox::warning(this, "Ошибка", "Введите название товара!");
    return;
    }
    Product p;
    p.id = getNextProductId();
    p.name = name;
    p.price = m_adminProdPriceSpin->value();
    p.stock = m_adminProdStockSpin->value();
    p.isActive = true;
    m_products.append(p);
    m_storage.saveProducts(m_products);
    refreshCatalogTable();
    refreshAdminProductsTable();
    m_adminProdNameEdit->clear();
    }
    void MainWindow::onUpdateProduct()
    {
    int row = m_adminProductsTable->currentRow();
    if (row < 0) {
    QMessageBox::warning(this, "Внимание", "Выберите товар для редактирования!");
    return;
    }
    int id = m_adminProductsTable->item(row, 0)->text().toInt();
    for (int i = 0; i < m_products.size(); ++i) {
    if (m_products[i].id == id) {
    m_products[i].name = m_adminProdNameEdit->text().trimmed();
    m_products[i].price = m_adminProdPriceSpin->value();
    m_products[i].stock = m_adminProdStockSpin->value();
    break;
    }
    }
    m_storage.saveProducts(m_products);
    refreshCatalogTable();
    refreshAdminProductsTable();
    }
    void MainWindow::onToggleProductActive()
    {
    int row = m_adminProductsTable->currentRow();
    if (row < 0) return;
    int id = m_adminProductsTable->item(row, 0)->text().toInt();
    for (int i = 0; i < m_products.size(); ++i) {
    if (m_products[i].id == id) {
    m_products[i].isActive = !m_products[i].isActive;
    break;
    }
    }
    m_storage.saveProducts(m_products);
    refreshCatalogTable();
    refreshAdminProductsTable();
    }
    void MainWindow::refreshAdminOrdersTable()
    {
    m_adminOrdersTable->setRowCount(0);
    for (int i = 0; i < m_orders.size(); ++i) {
    const Order &o = m_orders[i];
    int row = m_adminOrdersTable->rowCount();
    m_adminOrdersTable->insertRow(row);
    m_adminOrdersTable->setItem(row, 0, new QTableWidgetItem(QString::number(o.id)));
    m_adminOrdersTable->setItem(row, 1, new QTableWidgetItem(o.date));
    m_adminOrdersTable->setItem(row, 2, new QTableWidgetItem(o.status));
    m_adminOrdersTable->setItem(row, 3, new QTableWidgetItem(QString::number(o.totalSum, 'f', 2)));
    m_adminOrdersTable->setItem(row, 4, new QTableWidgetItem(o.fullName));
    m_adminOrdersTable->setItem(row, 5, new QTableWidgetItem(o.phone));
    m_adminOrdersTable->setItem(row, 6, new QTableWidgetItem(o.address));
    }
    }
    void MainWindow::onChangeOrderStatus()
    {
    int row = m_adminOrdersTable->currentRow();
    if (row < 0) {
    QMessageBox::warning(this, "Внимание", "Выберите заказ из списка!");
    return;
    }
    int id = m_adminOrdersTable->item(row, 0)->text().toInt();
    QString newStatus = m_adminStatusCombo->currentText();
    for (int i = 0; i < m_orders.size(); ++i) {
    if (m_orders[i].id == id) {
    m_orders[i].status = newStatus;
    break;
    }
    }
    m_storage.saveOrders(m_orders);
    refreshAdminOrdersTable();
    onSearchMyOrders();
    }
    void MainWindow::onGenerateReport()
    {
    QString startStr = m_reportStartDate->date().toString("yyyy-MM-dd");
    QString endStr = m_reportEndDate->date().toString("yyyy-MM-dd");
    double totalRevenue = 0.0;
    int count = 0;
    for (int i = 0; i < m_orders.size(); ++i) {
    if (m_orders[i].date >= startStr && m_orders[i].date <= endStr) {
    totalRevenue += m_orders[i].totalSum;
    count++;
    }
    }
    m_reportResultLabel->setText(QString("Заказов: %1 | Выручка: %2 руб.")
    .arg(count).arg(QString::number(totalRevenue, 'f', 2)));
    }
    int MainWindow::getNextProductId() const
    {
    int maxId = 0;
    for (int i = 0; i < m_products.size(); ++i) {
    if (m_products[i].id > maxId) maxId = m_products[i].id;
    }
    return maxId + 1;
    }
    int MainWindow::getNextOrderId() const
    {
    int maxId = 0;
    for (int i = 0; i < m_orders.size(); ++i) {
    if (m_orders[i].id > maxId) maxId = m_orders[i].id;
    }
    return maxId + 1;
    }
