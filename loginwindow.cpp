// loginwindow.cpp
#include "loginwindow.h"
#include "ui_loginwindow.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    setWindowTitle("BoardGame Warehouse — Вхід");
    this->showMaximized();
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

QString LoginWindow::getRole() const
{
    return userRole;
}

void LoginWindow::on_loginButton_clicked()
{
    QString login    = ui->loginLineEdit->text().trimmed();
    QString password = ui->passwordLineEdit->text().trimmed();

    if (login.isEmpty() || password.isEmpty())
    {
        QMessageBox::warning(this, "Помилка", "Введіть логін та пароль!");
        return;
    }

    QSqlQuery query;
    query.prepare(
        "SELECT role FROM Users "
        "WHERE username = :username AND passwordHash = :password"
        );
    query.bindValue(":username", login);
    query.bindValue(":password", password);

    qDebug() << "[Login] Спроба входу для:" << login;

    if (query.exec() && query.next())
    {
        userRole = query.value("role").toString();
        qDebug() << "[Login] Успіх! Роль:" << userRole;
        accept();
    }
    else
    {
        qDebug() << "[Login] Невдача. SQL помилка:" << query.lastError().text();
        QSqlQuery dbg("SELECT username, role FROM Users");
        dbg.exec();
        while (dbg.next())
        {
            qDebug() << "[Login] У БД є користувач:" << dbg.value(0).toString() << "роль:" << dbg.value(1).toString();
        }
        QMessageBox::critical(this, "Помилка", "Невірний логін або пароль!");
        ui->passwordLineEdit->clear();
        ui->passwordLineEdit->setFocus();
    }
}