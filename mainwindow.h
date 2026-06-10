// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QSqlQueryModel>
#include <QSqlRelationalTableModel>
#include <QSqlTableModel>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &role, QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void logoutRequested();

private slots:
    // Каталог
    void on_addGameButton_clicked();
    void on_editGameButton_clicked();
    void on_deleteGameButton_clicked();
    void on_searchLineEdit_textChanged(const QString &arg1);
    void on_addToCartButton_clicked();

    // Склад (НОВІ СЛОТИ КРОКУ 4)
    void on_addStockButton_clicked();
    void on_writeOffButton_clicked();
    void on_inventoryCheckButton_clicked(); // Провести інвентаризацію
    void on_criticalStockCheckBox_toggled(bool checked); // Фільтр дефіциту

    // Панель Адміністратора
    void on_addUserButton_clicked();
    void on_deleteUserButton_clicked();
    void on_changeStatusButton_clicked();

    void on_logoutButton_clicked();

private:
    Ui::MainWindow *ui;
    QString currentUserRole;

    QSqlQueryModel           *catalogModel   = nullptr;
    QSqlRelationalTableModel *inventoryModel = nullptr;
    QSqlTableModel           *usersModel     = nullptr;
    QSqlQueryModel           *ordersModel    = nullptr;

    void setupGamesTable();
    void setupInventoryTable();
    void setupUsersTable();
    void setupOrdersTable();

    void applyRoleAccess();

    void refreshGamesTable();
    void refreshInventoryTable();
    void refreshUsersTable();
    void refreshOrdersTable();
};

#endif // MAINWINDOW_H