// addgamedialog.cpp
#include "addgamedialog.h"
#include "ui_addgamedialog.h"
#include "databasemanager.h"
#include <QMessageBox>

AddGameDialog::AddGameDialog(QWidget *parent) : QDialog(parent), ui(new Ui::AddGameDialog)
{
    ui->setupUi(this); setWindowTitle("Додати / Редагувати гру");
}

AddGameDialog::~AddGameDialog() { delete ui; }

void AddGameDialog::loadGameData(int id, const QString &title, const QString &pub, const QString &sku, const QString &genre, double price)
{
    gameId = id; setWindowTitle("Редагувати гру");
    ui->titleLineEdit->setText(title); ui->publisherLineEdit->setText(pub);
    ui->skuLineEdit->setText(sku); ui->genreLineEdit->setText(genre); ui->priceSpinBox->setValue(price);
}

void AddGameDialog::accept()
{
    QString title = ui->titleLineEdit->text().trimmed(); QString sku = ui->skuLineEdit->text().trimmed();
    if (title.isEmpty() || sku.isEmpty()) { QMessageBox::warning(this, "Помилка", "Поля «Назва» та «Артикул» обов'язкові!"); return; }

    DatabaseManager db; QString err;
    if (db.saveGame(gameId, title, ui->publisherLineEdit->text().trimmed(), sku, ui->genreLineEdit->text().trimmed(), ui->priceSpinBox->value(), err))
    {
        QDialog::accept();
    }
    else
    {
        QMessageBox::critical(this, "Помилка", err);
    }
}