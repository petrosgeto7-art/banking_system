#ifndef STAT_CARD_H
#define STAT_CARD_H

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

class StatCard : public QFrame {
    Q_OBJECT
public:
    StatCard(const QString& title, const QString& value, const QString& color, QWidget* parent = nullptr);
};

#endif
