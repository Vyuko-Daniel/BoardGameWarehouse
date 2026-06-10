// databasemanager.cpp
#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager() {}

bool DatabaseManager::connectDB()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("warehouse.db");

    if (!db.open()) {
        qDebug() << "[DB] Помилка підключення:" << db.lastError().text();
        return false;
    }

    qDebug() << "[DB] Підключено до warehouse.db";
    return true;
}

bool DatabaseManager::initTables()
{
    QSqlQuery q;
    bool ok = true;

    ok &= q.exec(
        "CREATE TABLE IF NOT EXISTS Users ("
        "  id           INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  username     TEXT UNIQUE NOT NULL,"
        "  passwordHash TEXT NOT NULL,"
        "  role         TEXT NOT NULL"
        ")"
        );
    if (!ok) qDebug() << "[DB] Users:" << q.lastError().text();

    q.exec("INSERT OR REPLACE INTO Users (username, passwordHash, role) VALUES ('admin',   '1234', 'Адміністратор')");
    q.exec("INSERT OR REPLACE INTO Users (username, passwordHash, role) VALUES ('manager', '1234', 'Менеджер')");
    q.exec("INSERT OR REPLACE INTO Users (username, passwordHash, role) VALUES ('worker',  '1234', 'Комірник')");

    ok &= q.exec(
        "CREATE TABLE IF NOT EXISTS Games ("
        "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  title       TEXT NOT NULL,"
        "  publisher   TEXT,"
        "  SKU         TEXT UNIQUE NOT NULL,"
        "  genre       TEXT,"
        "  minPlayers  INTEGER DEFAULT 2,"
        "  maxPlayers  INTEGER DEFAULT 4,"
        "  basePrice   REAL    DEFAULT 0.0,"
        "  description TEXT"
        ")"
        );
    if (!ok) qDebug() << "[DB] Games:" << q.lastError().text();

    {
        QSqlQuery check("SELECT COUNT(*) FROM Games");
        if (check.exec() && check.next() && check.value(0).toInt() == 0) {
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('С.Т.А.Л.К.Е.Р. Настільна гра', 'Awaken Realms', 'SKU-STLK', 'Пригоди / Виживання', 1, 4, 3450.0)");
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('Колонізатори (Catan)', 'Kosmos', 'SKU-CATN', 'Стратегія', 3, 4, 1250.0)");
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('Ticket to Ride: Європа', 'Days of Wonder', 'SKU-TTR', 'Сімейна', 2, 5, 1800.0)");
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('Жах Аркгема (3-є видання)', 'Fantasy Flight Games', 'SKU-ARKH', 'Кооперативна / Комікси', 1, 6, 2600.0)");
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('Каркасон (Carcassonne)', 'Hans im Glück', 'SKU-CARC', 'Логічна / Стратегія', 2, 5, 850.0)");
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('Дюна: Імперіум', 'Dire Wolf', 'SKU-DUNE', 'Колодобудівна стратегія', 1, 4, 2100.0)");
            q.exec("INSERT INTO Games (title, publisher, SKU, genre, minPlayers, maxPlayers, basePrice) "
                   "VALUES ('Вибухові кошенята', 'Exploding Kittens', 'SKU-KITT', 'Карткова / Паті-гейм', 2, 5, 450.0)");
        }
    }

    ok &= q.exec(
        "CREATE TABLE IF NOT EXISTS Inventory ("
        "  id              INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  gameId          INTEGER NOT NULL,"
        "  quantity        INTEGER DEFAULT 0,"
        "  location        TEXT,"
        "  lastRestockDate TEXT,"
        "  status          TEXT DEFAULT 'В наявності',"
        "  FOREIGN KEY(gameId) REFERENCES Games(id)"
        ")"
        );
    if (!ok) qDebug() << "[DB] Inventory:" << q.lastError().text();
    {
        QSqlQuery check("SELECT COUNT(*) FROM Inventory");
        if (check.exec() && check.next() && check.value(0).toInt() == 0)
        {
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (1, 8, 'A-01', '2026-06-01', 'В наявності')");
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (2, 12, 'A-02', '2026-05-15', 'В наявності')");
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (3, 3, 'A-03', '2026-04-20', 'Критичний залишок')");
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (4, 0, 'B-01', '2026-03-10', 'Відсутній')");
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (5, 25, 'B-02', '2026-06-05', 'В наявності')");
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (6, 6, 'B-03', '2026-05-28', 'В наявності')");
            q.exec("INSERT INTO Inventory (gameId, quantity, location, lastRestockDate, status) VALUES (7, 0, 'C-01', '2026-02-14', 'Відсутній')");
        }
    }

    ok &= q.exec(
        "CREATE TABLE IF NOT EXISTS Orders ("
        "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  clientName  TEXT,"
        "  clientPhone TEXT,"
        "  orderDate   TEXT,"
        "  status      TEXT DEFAULT 'Новий',"
        "  totalSum    REAL DEFAULT 0.0"
        ")"
        );
    if (!ok) qDebug() << "[DB] Orders:" << q.lastError().text();

    ok &= q.exec(
        "CREATE TABLE IF NOT EXISTS OrderDetails ("
        "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  orderId     INTEGER NOT NULL,"
        "  gameId      INTEGER NOT NULL,"
        "  quantity    INTEGER DEFAULT 1,"
        "  priceAtSale REAL    DEFAULT 0.0,"
        "  FOREIGN KEY(orderId) REFERENCES Orders(id),"
        "  FOREIGN KEY(gameId)  REFERENCES Games(id)"
        ")"
        );
    if (!ok) qDebug() << "[DB] OrderDetails:" << q.lastError().text();

    return ok;
}



bool DatabaseManager::saveGame(int gameId, const QString &title, const QString &pub, const QString &sku, const QString &genre, double price, QString &errorMsg)
{
    QSqlQuery query;
    if (gameId == -1)
    {
        query.prepare("INSERT INTO Games (title, publisher, SKU, genre, basePrice) VALUES (:t, :p, :s, :g, :pr)");
    }
    else
    {
        query.prepare("UPDATE Games SET title=:t, publisher=:p, SKU=:s, genre=:g, basePrice=:pr WHERE id=:id");
        query.bindValue(":id", gameId);
    }
    query.bindValue(":t", title); query.bindValue(":p", pub); query.bindValue(":s", sku);
    query.bindValue(":g", genre); query.bindValue(":pr", price);

    if (query.exec())
    {
        if (gameId == -1)
        {
            int newId = query.lastInsertId().toInt();
            QSqlQuery invQuery;
            invQuery.prepare("INSERT INTO Inventory (gameId, quantity, status) VALUES (:gid, 0, 'Відсутній')");
            invQuery.bindValue(":gid", newId);
            invQuery.exec();
        }
        return true;
    }
    errorMsg = query.lastError().text();
    return false;
}

bool DatabaseManager::deleteGame(int gameId, QString &errorMsg)
{
    QSqlQuery q; q.prepare("DELETE FROM Games WHERE id = :id"); q.bindValue(":id", gameId);
    if (q.exec()) return true;
    errorMsg = q.lastError().text(); return false;
}

bool DatabaseManager::createOrder(int gameId, int qtyToOrder, double price, const QString &clientName, const QString &phone, int availableQty, QString &errorMsg)
{
    db.transaction();
    QSqlQuery q;
    double totalSum = price * qtyToOrder;

    q.prepare("INSERT INTO Orders (clientName, clientPhone, orderDate, status, totalSum) VALUES (:client, :phone, DATE('now'), 'Очікує оплати', :sum)");
    q.bindValue(":client", clientName); q.bindValue(":phone", phone); q.bindValue(":sum", totalSum);
    if (!q.exec()) { errorMsg = q.lastError().text(); db.rollback(); return false; }
    int orderId = q.lastInsertId().toInt();

    q.prepare("INSERT INTO OrderDetails (orderId, gameId, quantity, priceAtSale) VALUES (:oid, :gid, :qty, :price)");
    q.bindValue(":oid", orderId); q.bindValue(":gid", gameId); q.bindValue(":qty", qtyToOrder); q.bindValue(":price", price);
    if (!q.exec()) { errorMsg = q.lastError().text(); db.rollback(); return false; }

    int newQty = availableQty - qtyToOrder;
    QString newStatus = (newQty == 0) ? "Відсутній" : (newQty < 5 ? "Критичний залишок" : "В наявності");
    q.prepare("UPDATE Inventory SET quantity = :qty, status = :status WHERE gameId = :gid");
    q.bindValue(":qty", newQty); q.bindValue(":status", newStatus); q.bindValue(":gid", gameId);
    if (!q.exec()) { errorMsg = q.lastError().text(); db.rollback(); return false; }

    db.commit();
    return true;
}

bool DatabaseManager::changeOrderStatus(int orderId, const QString &newStatus, QString &errorMsg)
{
    db.transaction();
    QSqlQuery q;
    q.prepare("UPDATE Orders SET status = :status WHERE id = :id");
    q.bindValue(":status", newStatus); q.bindValue(":id", orderId);
    if (!q.exec()) { errorMsg = q.lastError().text(); db.rollback(); return false; }

    if (newStatus == "Скасовано")
    {
        QSqlQuery details; details.prepare("SELECT gameId, quantity FROM OrderDetails WHERE orderId = :oid"); details.bindValue(":oid", orderId);
        if (details.exec())
        {
            while (details.next())
            {
                int gameId = details.value("gameId").toInt(); int orderQty = details.value("quantity").toInt();
                QSqlQuery invQ; invQ.prepare("SELECT quantity FROM Inventory WHERE gameId = :gid"); invQ.bindValue(":gid", gameId);
                int stock = 0; if (invQ.exec() && invQ.next()) stock = invQ.value("quantity").toInt();
                int newQty = stock + orderQty;
                QString stat = (newQty == 0) ? "Відсутній" : (newQty < 5 ? "Критичний залишок" : "В наявності");

                QSqlQuery upInv; upInv.prepare("UPDATE Inventory SET quantity = :qty, status = :status WHERE gameId = :gid");
                upInv.bindValue(":qty", newQty); upInv.bindValue(":status", stat); upInv.bindValue(":gid", gameId);
                if (!upInv.exec()) { errorMsg = upInv.lastError().text(); db.rollback(); return false; }
            }
        }
    }
    db.commit(); return true;
}

bool DatabaseManager::addStock(int inventoryId, int currentQty, int addQty, QString &errorMsg)
{
    QSqlQuery q; q.prepare("UPDATE Inventory SET quantity = :qty, lastRestockDate = DATE('now'), status = 'В наявності' WHERE id = :id");
    q.bindValue(":qty", currentQty + addQty); q.bindValue(":id", inventoryId);
    if (q.exec()) return true;
    errorMsg = q.lastError().text(); return false;
}

bool DatabaseManager::writeOffStock(int inventoryId, int currentQty, int writeQty, QString &errorMsg)
{
    int newQty = currentQty - writeQty;
    QString stat = (newQty == 0) ? "Відсутній" : (newQty < 5 ? "Критичний залишок" : "В наявності");
    QSqlQuery q; q.prepare("UPDATE Inventory SET quantity = :qty, status = :status WHERE id = :id");
    q.bindValue(":qty", newQty); q.bindValue(":status", stat); q.bindValue(":id", inventoryId);
    if (q.exec()) return true;
    errorMsg = q.lastError().text(); return false;
}

bool DatabaseManager::adjustInventory(int inventoryId, int actualQty, QString &errorMsg)
{
    QString stat = (actualQty == 0) ? "Відсутній" : (actualQty < 5 ? "Критичний залишок" : "В наявності");
    QSqlQuery q; q.prepare("UPDATE Inventory SET quantity = :qty, status = :status WHERE id = :id");
    q.bindValue(":qty", actualQty); q.bindValue(":status", stat); q.bindValue(":id", inventoryId);
    if (q.exec()) return true;
    errorMsg = q.lastError().text(); return false;
}

bool DatabaseManager::addUser(const QString &login, const QString &pass, const QString &role, QString &errorMsg)
{
    QSqlQuery q; q.prepare("INSERT INTO Users (username, passwordHash, role) VALUES (:u, :p, :r)");
    q.bindValue(":u", login); q.bindValue(":p", pass); q.bindValue(":r", role);
    if (q.exec()) return true;
    errorMsg = q.lastError().text(); return false;
}

bool DatabaseManager::deleteUser(int userId, QString &errorMsg)
{
    QSqlQuery q; q.prepare("DELETE FROM Users WHERE id = :id"); q.bindValue(":id", userId);
    if (q.exec()) return true;
    errorMsg = q.lastError().text(); return false;
}