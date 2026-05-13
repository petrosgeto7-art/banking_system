#include "StatCard.h"

StatCard::StatCard(const QString& title, const QString& value, const QString& color, QWidget* parent)
    : QFrame(parent)
{
    setObjectName("statCard");
    QString stop2 = (color == "#2563eb") ? "#1e40af" :
                    (color == "#10b981") ? "#059669" : "#7c3aed";
    setStyleSheet(QString("background: qlineargradient(x1:0,y1:0,x2:1,y2:1, stop:0 %1, stop:1 %2); border-radius:12px;")
        .arg(color, stop2));
    
    QVBoxLayout* l = new QVBoxLayout(this);
    QLabel* t = new QLabel(title); t->setStyleSheet("color:rgba(255,255,255,0.8); font-size:12px;");
    QLabel* v = new QLabel(value); v->setStyleSheet("color:white; font-size:24px; font-weight:bold;");
    l->addWidget(t); l->addWidget(v);
}
