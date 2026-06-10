// databasemanager.h
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager();
    bool connectDB();
    bool initTables();

    // === БІЗНЕС-ЛОГІКА (Data Access Layer) ===
    bool saveGame(int gameId, const QString &title, const QString &pub, const QString &sku, const QString &genre, double price, QString &errorMsg);
    bool deleteGame(int gameId, QString &errorMsg);

    bool createOrder(int gameId, int qtyToOrder, double price, const QString &clientName, const QString &phone, int availableQty, QString &errorMsg);
    bool changeOrderStatus(int orderId, const QString &newStatus, QString &errorMsg);

    bool addStock(int inventoryId, int currentQty, int addQty, QString &errorMsg);
    bool writeOffStock(int inventoryId, int currentQty, int writeQty, QString &errorMsg);
    bool adjustInventory(int inventoryId, int actualQty, QString &errorMsg);

    bool addUser(const QString &login, const QString &pass, const QString &role, QString &errorMsg);
    bool deleteUser(int userId, QString &errorMsg);

private:
    QSqlDatabase db;
};

#endif // DATABASEMANAGER_H