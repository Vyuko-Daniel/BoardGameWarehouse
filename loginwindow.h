// loginwindow.h
#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QString>

namespace Ui { class LoginWindow; }

class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    QString getRole() const; // Повертає роль після успішного входу

private slots:
    void on_loginButton_clicked();

private:
    Ui::LoginWindow *ui;
    QString userRole;
};

#endif // LOGINWINDOW_H