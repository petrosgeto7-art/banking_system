#include "MainWindow.h"
#include <QMessageBox>
#include <QGridLayout>
#include <QHeaderView>
#include <QScrollArea>
#include <QSpacerItem>
#include <QDoubleValidator>
#include <QIntValidator>
#include <QFileDialog>
#include <QCamera>
#include <QMediaCaptureSession>
#include <QImageCapture>
#include <QVideoWidget>
#include <QApplication>
#include <QDir>
#include <QDateTime>

QWidget* MainWindow::createFinancialsPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Financials & Auditing"); t->setObjectName("pageTitle"); lay->addWidget(t);
    
    QFrame* stmtCard = new QFrame();
    stmtCard->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* stmtLay = new QVBoxLayout(stmtCard);
    QLabel* stmtTitle = new QLabel("Financial Statement"); 
    stmtTitle->setStyleSheet("font-size:18px; font-weight:bold; color:#38bdf8;");
    stmtLay->addWidget(stmtTitle);
    
    QGridLayout* stmtGrid = new QGridLayout();
    auto addRow = [&](int row, const QString& label, QLabel*& val, const QString& color) {
        QLabel* lbl = new QLabel(label); lbl->setStyleSheet("color:#94a3b8; font-size:14px;");
        val = new QLabel("--"); val->setStyleSheet(QString("color:%1; font-weight:bold; font-size:16px;").arg(color));
        stmtGrid->addWidget(lbl, row, 0); stmtGrid->addWidget(val, row, 1);
    };
    addRow(0, "Total Active Accounts:", m_finTotalAccounts, "#f8fafc");
    addRow(1, "Total Assets (All Balances):", m_finTotalAssets, "#34d399");
    addRow(2, "Total Liabilities (Active Loans):", m_finTotalLiabilities, "#f87171");
    addRow(3, "Net Equity (Assets - Liabilities):", m_finNetEquity, "#38bdf8");
    stmtLay->addLayout(stmtGrid);
    lay->addWidget(stmtCard);
    lay->addSpacing(10);
    
    QFrame* taxCard = new QFrame();
    taxCard->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* taxLay = new QVBoxLayout(taxCard);
    QLabel* taxTitle = new QLabel("Transaction Volume & Tax Report");
    taxTitle->setStyleSheet("font-size:18px; font-weight:bold; color:#a78bfa;");
    taxLay->addWidget(taxTitle);
    
    QGridLayout* taxGrid = new QGridLayout();
    auto addTaxRow = [&](int row, const QString& label, QLabel*& val, const QString& color) {
        QLabel* lbl = new QLabel(label); lbl->setStyleSheet("color:#94a3b8; font-size:14px;");
        val = new QLabel("--"); val->setStyleSheet(QString("color:%1; font-weight:bold; font-size:16px;").arg(color));
        taxGrid->addWidget(lbl, row, 0); taxGrid->addWidget(val, row, 1);
    };
    addTaxRow(0, "Total Deposits:", m_finTotalDeposits, "#34d399");
    addTaxRow(1, "Total Withdrawals:", m_finTotalWithdrawals, "#fb923c");
    addTaxRow(2, "Total Transfers:", m_finTotalTransfers, "#38bdf8");
    addTaxRow(3, "Estimated Tax Revenue (1% on W+T):", m_finTaxEstimate, "#f87171");
    taxLay->addLayout(taxGrid);
    lay->addWidget(taxCard);
    lay->addSpacing(10);
    
    QFrame* reconCard = new QFrame();
    reconCard->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* reconLay = new QVBoxLayout(reconCard);
    QLabel* reconTitle = new QLabel("Ledger Reconciliation");
    reconTitle->setStyleSheet("font-size:18px; font-weight:bold; color:#fbbf24;");
    reconLay->addWidget(reconTitle);
    QLabel* reconDesc = new QLabel("Compare the sum of all historical transactions against current account balances to ensure no discrepancies exist.");
    reconDesc->setStyleSheet("color:#94a3b8; font-size:13px;");
    reconDesc->setWordWrap(true);
    reconLay->addWidget(reconDesc);
    
    m_finReconciliationResult = new QLabel("Click 'Run Audit' to begin reconciliation...");
    m_finReconciliationResult->setStyleSheet("color:#94a3b8; font-size:14px; padding:10px 0px;");
    reconLay->addWidget(m_finReconciliationResult);
    
    QPushButton* auditBtn = new QPushButton("Run Audit"); auditBtn->setObjectName("actionBtn");
    auditBtn->setStyleSheet("background:#f59e0b; color:#1e293b; font-weight:bold;");
    connect(auditBtn, &QPushButton::clicked, this, &MainWindow::onRunReconciliation);
    reconLay->addWidget(auditBtn);
    lay->addWidget(reconCard);
    
    lay->addStretch();
    return page;
}

QWidget* MainWindow::createReportsPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setAlignment(Qt::AlignTop);
    lay->setSpacing(10);
    
    QLabel* t = new QLabel("Reports & Inbox");
    t->setObjectName("pageTitle");
    lay->addWidget(t);
    
    if (m_currentUser.getRole() == UserRole::ADMIN || m_currentUser.getRole() == UserRole::MANAGER) {
        m_reportsTable = new QTableWidget(0, 6);
        m_reportsTable->setHorizontalHeaderLabels({"ID", "Role", "Username", "Subject", "Message", "Status"});
        m_reportsTable->horizontalHeader()->setStretchLastSection(true);
        m_reportsTable->setSelectionBehavior(QTableWidget::SelectRows);
        m_reportsTable->setEditTriggers(QTableWidget::NoEditTriggers);
        lay->addWidget(m_reportsTable);
        
        QHBoxLayout* btnLay = new QHBoxLayout();
        QPushButton* refBtn = new QPushButton("Refresh"); refBtn->setObjectName("actionBtn");
        QPushButton* resBtn = new QPushButton("Mark as Resolved"); resBtn->setObjectName("actionBtn");
        btnLay->addStretch();
        btnLay->addWidget(refBtn);
        btnLay->addWidget(resBtn);
        lay->addLayout(btnLay);
        
        connect(refBtn, &QPushButton::clicked, this, &MainWindow::onRefreshReports);
        connect(resBtn, &QPushButton::clicked, this, &MainWindow::onResolveReport);
    } else {
        QLabel* desc = new QLabel("Send a message or report an issue to the Manager.");
        desc->setStyleSheet("color:#cbd5e1; margin-bottom: 10px;");
        lay->addWidget(desc);
        
        lay->addWidget(new QLabel("Subject:"));
        m_reportSubjectInput = new QLineEdit();
        lay->addWidget(m_reportSubjectInput);
        
        lay->addWidget(new QLabel("Message:"));
        m_reportMessageInput = new QTextEdit();
        lay->addWidget(m_reportMessageInput);
        
        QPushButton* sendBtn = new QPushButton("Send Report");
        sendBtn->setObjectName("actionBtn");
        lay->addWidget(sendBtn);
        lay->addStretch();
        
        connect(sendBtn, &QPushButton::clicked, this, &MainWindow::onSendReport);
    }
    
    return page;
}

void MainWindow::onRunReconciliation() {
    QVector<Account> allAccounts = m_bank->getAllAccounts();
    QVector<Transaction> allTrans = m_bank->getRecentTransactions(10000);
    
    double currentTotal = 0;
    for (const auto& acc : allAccounts) {
        currentTotal += acc.getBalance();
    }
    
    double ledgerTotal = 0;
    for (const auto& t : allTrans) {
        if (t.typeToString() == "Deposit") ledgerTotal += t.getAmount();
        else if (t.typeToString() == "Withdrawal") ledgerTotal -= t.getAmount();
    }
    
    double discrepancy = currentTotal - ledgerTotal;
    
    if (qAbs(discrepancy) < 0.01) {
        m_finReconciliationResult->setStyleSheet("color:#34d399; font-weight:bold; font-size:16px;");
        m_finReconciliationResult->setText("RECONCILED - Ledger matches all account balances perfectly.");
        showStatusMessage("Reconciliation Passed! Ledger is balanced.");
    } else {
        m_finReconciliationResult->setStyleSheet("color:#f87171; font-weight:bold; font-size:16px;");
        m_finReconciliationResult->setText(QString("DISCREPANCY DETECTED: %1 - Investigate immediately!").arg(formatCurrency(discrepancy)));
        showStatusMessage("Reconciliation FAILED! Discrepancy found.", true);
    }
}

void MainWindow::refreshFinancials() {
    QVector<Account> allAccounts = m_bank->getAllAccounts();
    QVector<Transaction> allTrans = m_bank->getRecentTransactions(10000);
    
    double totalAssets = 0;
    double totalLiabilities = 0;
    int totalAccountCount = allAccounts.size();
    
    for (const auto& acc : allAccounts) {
        totalAssets += acc.getBalance();
        totalLiabilities += acc.getLoanBalance();
    }
    double netEquity = totalAssets - totalLiabilities;
    
    double totalDeposits = 0, totalWithdrawals = 0, totalTransfers = 0;
    for (const auto& t : allTrans) {
        if (t.typeToString() == "Deposit") totalDeposits += t.getAmount();
        else if (t.typeToString() == "Withdrawal") totalWithdrawals += t.getAmount();
        else if (t.typeToString() == "Transfer") totalTransfers += t.getAmount();
    }
    
    double taxableVolume = totalWithdrawals + totalTransfers;
    double estimatedTax = taxableVolume * 0.01;
    
    m_finTotalAccounts->setText(QString::number(totalAccountCount));
    m_finTotalAssets->setText(formatCurrency(totalAssets));
    m_finTotalLiabilities->setText(formatCurrency(totalLiabilities));
    m_finNetEquity->setText(formatCurrency(netEquity));
    m_finTotalDeposits->setText(formatCurrency(totalDeposits));
    m_finTotalWithdrawals->setText(formatCurrency(totalWithdrawals));
    m_finTotalTransfers->setText(formatCurrency(totalTransfers));
    m_finTaxEstimate->setText(formatCurrency(estimatedTax));
}

void MainWindow::onSendReport() {
    QString sub = m_reportSubjectInput->text().trimmed();
    QString msg = m_reportMessageInput->toPlainText().trimmed();
    
    if (sub.isEmpty() || msg.isEmpty()) {
        showStatusMessage("Subject and message cannot be empty.", true);
        return;
    }
    
    if (m_bank->submitReport(m_currentUser.getUsername(), m_currentUser.roleString(), sub, msg)) {
        showStatusMessage("Report sent successfully.");
        m_reportSubjectInput->clear();
        m_reportMessageInput->clear();
    } else {
        showStatusMessage("Failed to send report.", true);
    }
}

void MainWindow::onResolveReport() {
    int row = m_reportsTable->currentRow();
    if (row < 0) {
        showStatusMessage("Please select a report to resolve.", true);
        return;
    }
    int id = m_reportsTable->item(row, 0)->text().toInt();
    if (m_bank->resolveReport(id)) {
        showStatusMessage("Report marked as resolved.");
        onRefreshReports();
    } else {
        showStatusMessage("Failed to update report.", true);
    }
}

void MainWindow::onRefreshReports() {
    if (m_currentUser.getRole() != UserRole::ADMIN && m_currentUser.getRole() != UserRole::MANAGER) return;
    
    QVector<Report> reports = m_bank->getAllReports();
    m_reportsTable->setRowCount(reports.size());
    for (int i = 0; i < reports.size(); ++i) {
        m_reportsTable->setItem(i, 0, new QTableWidgetItem(QString::number(reports[i].reportId)));
        
        QTableWidgetItem* roleItem = new QTableWidgetItem(reports[i].senderRole);
        if (reports[i].senderRole == "Customer") roleItem->setForeground(QColor("#38bdf8"));
        else roleItem->setForeground(QColor("#a78bfa"));
        m_reportsTable->setItem(i, 1, roleItem);
        
        m_reportsTable->setItem(i, 2, new QTableWidgetItem(reports[i].senderUsername));
        m_reportsTable->setItem(i, 3, new QTableWidgetItem(reports[i].subject));
        m_reportsTable->setItem(i, 4, new QTableWidgetItem(reports[i].message));
        
        QTableWidgetItem* statusItem = new QTableWidgetItem(reports[i].status);
        if (reports[i].status == "Unread") statusItem->setForeground(QColor("#f87171"));
        else statusItem->setForeground(QColor("#10b981"));
        m_reportsTable->setItem(i, 5, statusItem);
    }
}