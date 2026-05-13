#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include "DatabaseManager.h"
#include "Bank.h"
#include "MainWindow.h"
#include "LoginDialog.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Simple Banking System");
    app.setOrganizationName("DSA Project");

    DatabaseManager dbManager;

    QString dbHost     = "localhost";
    int     dbPort     = 3306;
    QString dbName     = "banking_system";
    QString dbUser     = "root";
    QString dbPassword = "1999Pa@0723";

    bool dbConnected = dbManager.connect(dbHost, dbPort, dbName, dbUser, dbPassword);

    if (!dbConnected) {
        QMessageBox::warning(nullptr, "Database Warning",
            "Could not connect to MySQL database.\n\n"
            "The application will run with in-memory data only.\n"
            "Data will NOT be saved between sessions.\n\n"
            "To enable persistence:\n"
            "1. Install and start MySQL Server\n"
            "2. Run database/schema.sql to create the database\n"
            "3. Update connection settings in main.cpp\n\n"
            "Error: " + dbManager.lastError());
    }

    while (true) {
        LoginDialog loginDialog(&dbManager);
        if (loginDialog.exec() != QDialog::Accepted) {
            break;
        }

        User loggedInUser = loginDialog.getLoggedInUser();
        
        Bank bank(&dbManager);
        MainWindow window(&bank, loggedInUser);
        window.show();

        int exitCode = app.exec();
        if (exitCode != 42) {
            break;
        }
    }

    return 0;
}
