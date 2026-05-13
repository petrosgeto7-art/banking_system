#ifndef BASE_DASHBOARD_H
#define BASE_DASHBOARD_H

#include <QWidget>
#include <QLabel>
#include <QTableWidget>
#include <QStackedWidget>
#include "Bank.h"
#include "User.h"

class BaseDashboard : public QWidget {
    Q_OBJECT
public:
    BaseDashboard(Bank* bank, const User& user, QWidget* parent = nullptr)
        : QWidget(parent), m_bank(bank), m_currentUser(user) {}

signals:
    void statusMessageRequested(const QString& message, bool isError = false);
    void pageChangeRequested(int index);

protected:
    Bank* m_bank;
    User m_currentUser;

    QString formatId(int id) const { return QString("%1").arg(id, 7, 10, QChar('0')); }
};

#endif
