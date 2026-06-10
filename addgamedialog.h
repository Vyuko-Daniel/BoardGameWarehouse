// addgamedialog.h
#ifndef ADDGAMEDIALOG_H
#define ADDGAMEDIALOG_H

#include <QDialog>
#include <QString>

namespace Ui { class AddGameDialog; }

class AddGameDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddGameDialog(QWidget *parent = nullptr);
    ~AddGameDialog();

    void accept() override; // Перехоплюємо OK — зберігаємо в БД
    void loadGameData(int id, const QString &title, const QString &pub,
                      const QString &sku, const QString &genre, double price);

private:
    Ui::AddGameDialog *ui;
    int gameId = -1; // -1 = режим додавання; >0 = режим редагування
};

#endif // ADDGAMEDIALOG_H