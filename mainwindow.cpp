// mainwindow.cpp
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "addgamedialog.h"
#include "databasemanager.h"

#include <QSqlQueryModel>
#include <QSqlRelationalTableModel>
#include <QSqlTableModel>
#include <QSqlRelation>
#include <QSqlRelationalDelegate>
#include <QMessageBox>
#include <QInputDialog>

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QDialogButtonBox>
#include <QComboBox>

MainWindow::MainWindow(const QString &role, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), currentUserRole(role)
{
    ui->setupUi(this);
    this->showMaximized();

    setupGamesTable();
    setupInventoryTable();
    setupUsersTable();
    setupOrdersTable();
    applyRoleAccess();
}

MainWindow::~MainWindow() { delete ui; }


void MainWindow::setupGamesTable()
{
    catalogModel = new QSqlQueryModel(this);
    refreshGamesTable();
    catalogModel->setHeaderData(0, Qt::Horizontal, "ID"); catalogModel->setHeaderData(1, Qt::Horizontal, "Назва гри");
    catalogModel->setHeaderData(2, Qt::Horizontal, "Видавець"); catalogModel->setHeaderData(3, Qt::Horizontal, "Артикул");
    catalogModel->setHeaderData(4, Qt::Horizontal, "Жанр"); catalogModel->setHeaderData(5, Qt::Horizontal, "Ціна (грн)");
    catalogModel->setHeaderData(6, Qt::Horizontal, "Залишок (шт)");
    ui->gamesTableView->setModel(catalogModel); ui->gamesTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->gamesTableView->setEditTriggers(QAbstractItemView::NoEditTriggers); ui->gamesTableView->resizeColumnsToContents();
    ui->gamesTableView->horizontalHeader()->setStretchLastSection(true); ui->gamesTableView->hideColumn(0);
}

void MainWindow::setupInventoryTable()
{
    inventoryModel = new QSqlRelationalTableModel(this); inventoryModel->setTable("Inventory");
    inventoryModel->setEditStrategy(QSqlRelationalTableModel::OnManualSubmit);
    inventoryModel->setRelation(1, QSqlRelation("Games", "id", "title")); inventoryModel->select();
    inventoryModel->setHeaderData(0, Qt::Horizontal, "ID"); inventoryModel->setHeaderData(1, Qt::Horizontal, "Гра");
    inventoryModel->setHeaderData(2, Qt::Horizontal, "Кількість"); inventoryModel->setHeaderData(3, Qt::Horizontal, "Місце зберігання");
    inventoryModel->setHeaderData(4, Qt::Horizontal, "Дата поповнення"); inventoryModel->setHeaderData(5, Qt::Horizontal, "Статус");
    ui->inventoryTableView->setModel(inventoryModel); ui->inventoryTableView->setItemDelegate(new QSqlRelationalDelegate(ui->inventoryTableView));
    ui->inventoryTableView->setSelectionBehavior(QAbstractItemView::SelectRows); ui->inventoryTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->inventoryTableView->resizeColumnsToContents(); ui->inventoryTableView->horizontalHeader()->setStretchLastSection(true); ui->inventoryTableView->hideColumn(0);
}

void MainWindow::setupUsersTable()
{
    usersModel = new QSqlTableModel(this); usersModel->setTable("Users"); refreshUsersTable();
    usersModel->setHeaderData(0, Qt::Horizontal, "ID"); usersModel->setHeaderData(1, Qt::Horizontal, "Логін працівника");
    usersModel->setHeaderData(3, Qt::Horizontal, "Посада (Роль)");
    ui->usersTableView->setModel(usersModel); ui->usersTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->usersTableView->setEditTriggers(QAbstractItemView::NoEditTriggers); ui->usersTableView->resizeColumnsToContents();
    ui->usersTableView->horizontalHeader()->setStretchLastSection(true); ui->usersTableView->hideColumn(0); ui->usersTableView->hideColumn(2);
}

void MainWindow::setupOrdersTable()
{
    ordersModel = new QSqlQueryModel(this); refreshOrdersTable();
    ordersModel->setHeaderData(0, Qt::Horizontal, "№"); ordersModel->setHeaderData(1, Qt::Horizontal, "ПІБ Клієнта");
    ordersModel->setHeaderData(2, Qt::Horizontal, "Телефон"); ordersModel->setHeaderData(3, Qt::Horizontal, "Дата");
    ordersModel->setHeaderData(4, Qt::Horizontal, "Статус"); ordersModel->setHeaderData(5, Qt::Horizontal, "Сума (грн)");
    ui->ordersTableView->setModel(ordersModel); ui->ordersTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->ordersTableView->setEditTriggers(QAbstractItemView::NoEditTriggers); ui->ordersTableView->resizeColumnsToContents();
    ui->ordersTableView->horizontalHeader()->setStretchLastSection(true);
}

void MainWindow::refreshGamesTable()
{
    if (catalogModel)
    {
        QString searchText = ui->searchLineEdit->text().trimmed();
        QString queryStr = QString("SELECT g.id, g.title, g.publisher, g.SKU, g.genre, g.basePrice, COALESCE(i.quantity, 0) as qty FROM Games g LEFT JOIN Inventory i ON g.id = i.gameId WHERE g.title LIKE '%%1%' OR g.SKU LIKE '%%1%' OR g.genre LIKE '%%1%' ORDER BY g.id ASC").arg(searchText);
        catalogModel->setQuery(queryStr); ui->gamesTableView->resizeColumnsToContents();
    }
}

void MainWindow::refreshInventoryTable() { if (inventoryModel) inventoryModel->select(); }
void MainWindow::refreshUsersTable() { if (usersModel) usersModel->select(); }
void MainWindow::refreshOrdersTable() { if (ordersModel) ordersModel->setQuery("SELECT id, clientName, clientPhone, orderDate, status, totalSum FROM Orders ORDER BY id DESC"); }

void MainWindow::applyRoleAccess()
{
    if (currentUserRole != "Адміністратор") { int t = ui->tabWidget->indexOf(ui->tab_3); if (t != -1) ui->tabWidget->removeTab(t); }
    if (currentUserRole == "Комірник") { int t = ui->tabWidget->indexOf(ui->tab); if (t != -1) ui->tabWidget->removeTab(t); }
    else if (currentUserRole == "Менеджер")
    {
        ui->addGameButton->setVisible(false); ui->editGameButton->setVisible(false); ui->deleteGameButton->setVisible(false);
        int t = ui->tabWidget->indexOf(ui->tab_2); if (t != -1) ui->tabWidget->removeTab(t);
    }
}

void MainWindow::on_searchLineEdit_textChanged(const QString &arg1) { Q_UNUSED(arg1); refreshGamesTable(); }
void MainWindow::on_logoutButton_clicked() { emit logoutRequested(); this->close(); }



void MainWindow::on_addToCartButton_clicked()
{
    QModelIndex index = ui->gamesTableView->currentIndex();
    if (!index.isValid()) return;
    int row = index.row();
    int gameId = catalogModel->data(catalogModel->index(row, 0)).toInt();
    QString title = catalogModel->data(catalogModel->index(row, 1)).toString();
    double price = catalogModel->data(catalogModel->index(row, 5)).toDouble();
    int availableQty = catalogModel->data(catalogModel->index(row, 6)).toInt();

    if (availableQty <= 0) { QMessageBox::critical(this, "Помилка", "Немає на складі!"); return; }

    bool ok; int qtyToOrder = QInputDialog::getInt(this, "Створення замовлення", QString("Кількість '%1':").arg(title), 1, 1, availableQty, 1, &ok);
    if (!ok) return;

    QDialog dlg(this); dlg.setWindowTitle("Дані клієнта");
    QFormLayout *fl = new QFormLayout(&dlg);
    QLineEdit *ln = new QLineEdit(&dlg), *fn = new QLineEdit(&dlg), *mn = new QLineEdit(&dlg), *ph = new QLineEdit(&dlg);
    fl->addRow("Прізвище:", ln); fl->addRow("Ім'я:", fn); fl->addRow("По-батькові:", mn); fl->addRow("Телефон:", ph);
    QDialogButtonBox *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg); fl->addWidget(bb);
    connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept); connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted || ln->text().isEmpty() || ph->text().isEmpty()) return;
    QString clientFullName = QString("%1 %2 %3").arg(ln->text(), fn->text(), mn->text()).trimmed();

    DatabaseManager db; QString err;
    if (db.createOrder(gameId, qtyToOrder, price, clientFullName, ph->text(), availableQty, err)) {
        QMessageBox::information(this, "Успіх", "Замовлення створено!");
        refreshGamesTable(); refreshInventoryTable(); refreshOrdersTable();
    } else QMessageBox::critical(this, "Помилка", err);
}

void MainWindow::on_changeStatusButton_clicked()
{
    QModelIndex index = ui->ordersTableView->currentIndex();
    if (!index.isValid()) return;
    int orderId = ordersModel->data(ordersModel->index(index.row(), 0)).toInt();
    QString oldStatus = ordersModel->data(ordersModel->index(index.row(), 4)).toString();
    if (oldStatus == "Скасовано" || oldStatus == "Доставлено") return;

    QDialog dlg(this); QFormLayout *fl = new QFormLayout(&dlg);
    QComboBox *cb = new QComboBox(&dlg); cb->addItems({"Очікує оплати", "Оплачено", "Комплектується", "Відправлено", "Доставлено", "Скасовано"}); cb->setCurrentText(oldStatus);
    fl->addRow("Новий стан:", cb);
    QDialogButtonBox *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg); fl->addWidget(bb);
    connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept); connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted && cb->currentText() != oldStatus)
    {
        DatabaseManager db; QString err;
        if (db.changeOrderStatus(orderId, cb->currentText(), err))
        {
            refreshOrdersTable(); refreshGamesTable(); refreshInventoryTable();
        }
        else QMessageBox::critical(this, "Помилка", err);
    }
}

void MainWindow::on_addStockButton_clicked()
{
    QModelIndex index = ui->inventoryTableView->currentIndex();
    if (!index.isValid()) return;
    int invId = inventoryModel->data(inventoryModel->index(index.row(), 0)).toInt();
    int currentQty = inventoryModel->data(inventoryModel->index(index.row(), 2)).toInt();

    bool ok; int addQty = QInputDialog::getInt(this, "Оприбуткування", "Введіть кількість:", 1, 1, 9999, 1, &ok);
    if (ok)
    {
        DatabaseManager db; QString err;
        if (db.addStock(invId, currentQty, addQty, err)) refreshInventoryTable();
        else QMessageBox::critical(this, "Помилка", err);
    }
}

void MainWindow::on_writeOffButton_clicked()
{
    QModelIndex index = ui->inventoryTableView->currentIndex();
    if (!index.isValid()) return;
    int invId = inventoryModel->data(inventoryModel->index(index.row(), 0)).toInt();
    int currentQty = inventoryModel->data(inventoryModel->index(index.row(), 2)).toInt();

    bool ok; int writeQty = QInputDialog::getInt(this, "Списання", "Кількість:", 1, 1, currentQty > 0 ? currentQty : 1, 1, &ok);
    if (ok && writeQty <= currentQty)
    {
        DatabaseManager db; QString err;
        if (db.writeOffStock(invId, currentQty, writeQty, err)) refreshInventoryTable();
        else QMessageBox::critical(this, "Помилка", err);
    }
}

void MainWindow::on_inventoryCheckButton_clicked() {
    QModelIndex index = ui->inventoryTableView->currentIndex();
    if (!index.isValid()) return;
    int invId = inventoryModel->data(inventoryModel->index(index.row(), 0)).toInt();
    int dbQty = inventoryModel->data(inventoryModel->index(index.row(), 2)).toInt();

    bool ok; int actualQty = QInputDialog::getInt(this, "Фактична наявність", "Введіть фактичну кількість:", dbQty, 0, 9999, 1, &ok);
    if (ok && actualQty != dbQty) {
        DatabaseManager db; QString err;
        if (db.adjustInventory(invId, actualQty, err))
        {
            refreshInventoryTable(); refreshGamesTable(); QMessageBox::information(this, "Успіх", "Залишки скориговано.");
        }
        else QMessageBox::critical(this, "Помилка", err);
    }
}

void MainWindow::on_addUserButton_clicked() {
    QDialog dlg(this); QFormLayout *fl = new QFormLayout(&dlg);
    QLineEdit *log = new QLineEdit(&dlg), *pass = new QLineEdit(&dlg); pass->setEchoMode(QLineEdit::Password);
    QComboBox *role = new QComboBox(&dlg); role->addItems({"Менеджер", "Комірник", "Адміністратор"});
    fl->addRow("Логін:", log); fl->addRow("Пароль:", pass); fl->addRow("Роль:", role);
    QDialogButtonBox *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg); fl->addWidget(bb);
    connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept); connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted && !log->text().isEmpty())
    {
        DatabaseManager db; QString err;
        if (db.addUser(log->text().trimmed(), pass->text().trimmed(), role->currentText(), err)) refreshUsersTable();
        else QMessageBox::critical(this, "Помилка", err);
    }
}

void MainWindow::on_deleteUserButton_clicked() {
    QModelIndex index = ui->usersTableView->currentIndex();
    if (!index.isValid()) return;
    int userId = usersModel->data(usersModel->index(index.row(), 0)).toInt();
    QString uname = usersModel->data(usersModel->index(index.row(), 1)).toString();

    if (uname == "admin") return;
    if (QMessageBox::question(this, "Видалення", "Видалити?") == QMessageBox::Yes)
    {
        DatabaseManager db; QString err;
        if (db.deleteUser(userId, err)) refreshUsersTable();
    }
}

void MainWindow::on_deleteGameButton_clicked() {
    QModelIndex index = ui->gamesTableView->currentIndex();
    if (!index.isValid()) return;
    int gameId = catalogModel->data(catalogModel->index(index.row(), 0)).toInt();
    if (QMessageBox::question(this, "Видалення", "Видалити гру?") == QMessageBox::Yes)
    {
        DatabaseManager db; QString err;
        if (db.deleteGame(gameId, err)) refreshGamesTable();
    }
}

void MainWindow::on_addGameButton_clicked() { AddGameDialog dlg(this); if (dlg.exec() == QDialog::Accepted) refreshGamesTable(); }
void MainWindow::on_editGameButton_clicked()
{
    QModelIndex idx = ui->gamesTableView->currentIndex(); if (!idx.isValid()) return;
    int id = catalogModel->data(catalogModel->index(idx.row(), 0)).toInt();
    AddGameDialog dlg(this);
    dlg.loadGameData(id, catalogModel->data(catalogModel->index(idx.row(), 1)).toString(), catalogModel->data(catalogModel->index(idx.row(), 2)).toString(), catalogModel->data(catalogModel->index(idx.row(), 3)).toString(), catalogModel->data(catalogModel->index(idx.row(), 4)).toString(), catalogModel->data(catalogModel->index(idx.row(), 5)).toDouble());
    if (dlg.exec() == QDialog::Accepted) refreshGamesTable();
}

void MainWindow::on_criticalStockCheckBox_toggled(bool checked)
{
    if (inventoryModel) { inventoryModel->setFilter(checked ? "quantity < 5" : ""); inventoryModel->select(); }
}