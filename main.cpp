// main.cpp
#include <QApplication>
#include "databasemanager.h"
#include "loginwindow.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    DatabaseManager dbManager;
    if (!dbManager.connectDB()) return -1;
    dbManager.initTables();


    QString darkTheme = R"(
        QWidget {
            background-color: #2b2b2b;
            color: #a9b7c6;
            font-family: "Segoe UI", sans-serif;
            font-size: 13px;
        }
        QDialog, QMessageBox, QInputDialog {
            background-color: #2b2b2b;
        }
        QTabWidget::pane { border: 1px solid #444444; background: #313335; border-radius: 6px; }
        QTabBar::tab { background: #3c3f41; color: #8c939d; padding: 8px 20px; margin-right: 2px; border-top-left-radius: 6px; border-top-right-radius: 6px; }
        QTabBar::tab:selected { background: #4e5254; color: #ffffff; border-bottom: 2px solid #6272a4; }
        QTabBar::tab:hover:!selected { background: #45494a; color: #a9b7c6; }
        QTableView { background-color: #313335; alternate-background-color: #383a3c; gridline-color: #555555; border: 1px solid #444444; border-radius: 4px; selection-background-color: #4b6eaf; selection-color: #ffffff; }
        QHeaderView, QHeaderView::section, QTableCornerButton::section { background-color: #3c3f41; color: #a9b7c6; padding: 5px; border: none; border-right: 1px solid #555555; border-bottom: 1px solid #555555; font-weight: bold; }
        QPushButton { background-color: #4b6eaf; color: #ffffff; border: none; border-radius: 5px; padding: 7px 15px; font-weight: bold; }
        QPushButton:hover { background-color: #5d82c8; }
        QPushButton:pressed { background-color: #3a5587; }
        QPushButton#deleteGameButton, QPushButton#writeOffButton, QPushButton#deleteUserButton { background-color: #a95252; }
        QPushButton#deleteGameButton:hover, QPushButton#writeOffButton:hover, QPushButton#deleteUserButton:hover { background-color: #c96262; }
        QPushButton#addToCartButton { background-color: #3f704d; }
        QPushButton#addToCartButton:hover { background-color: #4e8a5f; }
        QLineEdit, QComboBox, QSpinBox { padding: 6px; border: 1px solid #555555; border-radius: 4px; background: #222222; color: #a9b7c6; }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus { border: 1px solid #6272a4; }
    )";

    bool keepRunning = true;
    while (keepRunning)
    {
        app.setStyleSheet("");

        LoginWindow loginWin;
        if (loginWin.exec() == QDialog::Accepted)
        {
            app.setStyleSheet(darkTheme);

            QString role = loginWin.getRole();
            MainWindow w(role);
            bool loggedOut = false;

            QObject::connect(&w, &MainWindow::logoutRequested, [&]()
            {
                loggedOut = true;
            });

            w.show();
            app.exec();

            if (!loggedOut) keepRunning = false;
        }
        else{keepRunning = false;}



    }

    return 0;
}