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

QWidget* MainWindow::createAllAccountsPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QHBoxLayout* header = new QHBoxLayout();
    QLabel* t = new QLabel("All Accounts"); t->setObjectName("pageTitle"); header->addWidget(t);
    header->addStretch();
    
    m_allAccountsSearchInput = new QLineEdit();
    m_allAccountsSearchInput->setPlaceholderText("Search Name or ID...");
    m_allAccountsSearchInput->setFixedWidth(200);
    connect(m_allAccountsSearchInput, &QLineEdit::textChanged, this, &MainWindow::refreshAccountTable);
    header->addWidget(m_allAccountsSearchInput);
    header->addSpacing(10);
    QLabel* sortLabel = new QLabel("Sort by:"); sortLabel->setStyleSheet("font-size:13px; color:#cbd5e1;");
    header->addWidget(sortLabel);
    m_sortCombo = new QComboBox();
    m_sortCombo->addItems({"ID (Asc)", "ID (Desc)", "Name (A-Z)", "Name (Z-A)", "Balance (Low-High)", "Balance (High-Low)"});
    connect(m_sortCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSortChanged);
    header->addWidget(m_sortCombo);
    QPushButton* refresh = new QPushButton("Refresh"); refresh->setObjectName("actionBtn");
    connect(refresh, &QPushButton::clicked, this, &MainWindow::refreshAccountTable); header->addWidget(refresh);
    QPushButton* del = new QPushButton("Delete Selected"); del->setObjectName("dangerBtn");
    connect(del, &QPushButton::clicked, this, &MainWindow::onDeleteAccount); header->addWidget(del);
    lay->addLayout(header);
    m_accountsTable = new QTableWidget(0, 3);
    m_accountsTable->setHorizontalHeaderLabels({"Account ID", "Name", "Balance"});
    m_accountsTable->horizontalHeader()->setStretchLastSection(true);
    m_accountsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_accountsTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_accountsTable->setSelectionBehavior(QTableWidget::SelectRows);
    connect(m_accountsTable, &QTableWidget::cellDoubleClicked, this, &MainWindow::onAccountDoubleClicked);
    lay->addWidget(m_accountsTable);
    return page;
}

QWidget* MainWindow::createSearchPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Search Account"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QHBoxLayout* bar = new QHBoxLayout();
    m_searchInput = new QLineEdit(); m_searchInput->setPlaceholderText("Enter Account ID or Name...");
    bar->addWidget(m_searchInput);
    QPushButton* btn = new QPushButton("Search"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onSearch); bar->addWidget(btn);
    lay->addLayout(bar);
    m_searchResultsTable = new QTableWidget(0, 3);
    m_searchResultsTable->setHorizontalHeaderLabels({"Account ID", "Name", "Balance"});
    m_searchResultsTable->horizontalHeader()->setStretchLastSection(true);
    m_searchResultsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_searchResultsTable->setEditTriggers(QTableWidget::NoEditTriggers);
    lay->addWidget(m_searchResultsTable);
    return page;
}

QWidget* MainWindow::createEditAccountPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Edit Account"); t->setObjectName("pageTitle"); lay->addWidget(t);
    QFrame* form = new QFrame(); form->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QVBoxLayout* fl = new QVBoxLayout(form);
    QLabel* l1 = new QLabel("Account ID:"); l1->setObjectName("formLabel"); fl->addWidget(l1);
    m_editIdInput = new QLineEdit(); m_editIdInput->setPlaceholderText("Enter account ID to edit");
    m_editIdInput->setValidator(new QIntValidator(1, 999999, this)); fl->addWidget(m_editIdInput);
    fl->addSpacing(10);
    QLabel* l2 = new QLabel("New Account Holder Name:"); l2->setObjectName("formLabel"); fl->addWidget(l2);
    m_editNameInput = new QLineEdit(); m_editNameInput->setPlaceholderText("Enter new name"); fl->addWidget(m_editNameInput);
    fl->addSpacing(15);
    QHBoxLayout* btnLay = new QHBoxLayout();
    QPushButton* cancelBtn = new QPushButton("Cancel"); cancelBtn->setObjectName("dangerBtn");
    connect(cancelBtn, &QPushButton::clicked, this, [this](){ m_stackedWidget->setCurrentIndex(0); });
    QPushButton* btn = new QPushButton("Update Account"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onEditAccount);
    btnLay->addWidget(cancelBtn); btnLay->addWidget(btn);
    fl->addLayout(btnLay);
    fl->addStretch();
    lay->addWidget(form); lay->addStretch();
    return page;
}

QWidget* MainWindow::createHistoryPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Global Transaction History"); t->setObjectName("pageTitle"); lay->addWidget(t);
    
    QHBoxLayout* bar = new QHBoxLayout();
    bar->addStretch();
    m_btnEditTransaction = new QPushButton("Edit Transaction");
    m_btnEditTransaction->setObjectName("actionBtn");
    m_btnEditTransaction->hide(); // Hidden by default, shown by applyRolePermissions
    connect(m_btnEditTransaction, &QPushButton::clicked, this, &MainWindow::onEditTransaction);
    bar->addWidget(m_btnEditTransaction);
    
    QPushButton* btn = new QPushButton("Refresh History"); btn->setObjectName("actionBtn");
    connect(btn, &QPushButton::clicked, this, &MainWindow::onViewHistory); bar->addWidget(btn);
    lay->addLayout(bar);

    m_historyTable = new QTableWidget(0, 6);
    m_historyTable->setHorizontalHeaderLabels({"Trans ID", "Account ID", "Type", "Amount", "Target Acc", "Date/Time"});
    m_historyTable->horizontalHeader()->setStretchLastSection(true);
    m_historyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_historyTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_historyTable->setSelectionBehavior(QTableWidget::SelectRows);
    lay->addWidget(m_historyTable);
    return page;
}

QWidget* MainWindow::createAccountDetailPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    
    QHBoxLayout* headerLay = new QHBoxLayout();
    m_detailTitleLabel = new QLabel("Account Detail"); 
    m_detailTitleLabel->setObjectName("pageTitle");
    headerLay->addWidget(m_detailTitleLabel);
    
    headerLay->addStretch();
    QPushButton* backBtn = new QPushButton("Back to Accounts");
    backBtn->setObjectName("actionBtn");
    connect(backBtn, &QPushButton::clicked, this, &MainWindow::showAllAccounts);
    headerLay->addWidget(backBtn);
    lay->addLayout(headerLay);

    QFrame* infoCard = new QFrame(); 
    infoCard->setStyleSheet("background:#1e293b; border-radius:12px; padding:20px;");
    QGridLayout* fl = new QGridLayout(infoCard);
    
    QLabel* l1 = new QLabel("Account ID:"); l1->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l1, 0, 0);
    m_detailIdVal = new QLabel("-"); m_detailIdVal->setStyleSheet("font-weight:bold; color:#f8fafc; font-size:14px;");
    fl->addWidget(m_detailIdVal, 0, 1);
    
    QLabel* l2 = new QLabel("Name:"); l2->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l2, 1, 0);
    m_detailNameVal = new QLabel("-"); m_detailNameVal->setStyleSheet("font-weight:bold; color:#f8fafc; font-size:14px;");
    fl->addWidget(m_detailNameVal, 1, 1);
    
    QLabel* l3 = new QLabel("Balance:"); l3->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l3, 2, 0);
    m_detailBalanceVal = new QLabel("-"); m_detailBalanceVal->setStyleSheet("font-weight:bold; color:#10b981; font-size:16px;");
    fl->addWidget(m_detailBalanceVal, 2, 1);

    QLabel* l4 = new QLabel("National ID:"); l4->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l4, 3, 0);
    m_detailNidVal = new QLabel("-"); m_detailNidVal->setStyleSheet("color:#cbd5e1;");
    fl->addWidget(m_detailNidVal, 3, 1);
    
    QLabel* l5 = new QLabel("Loan Debt:"); l5->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l5, 0, 2);
    m_detailLoanBalanceVal = new QLabel("-"); m_detailLoanBalanceVal->setStyleSheet("font-weight:bold; color:#f43f5e; font-size:14px;");
    fl->addWidget(m_detailLoanBalanceVal, 0, 3);

    QLabel* l6 = new QLabel("Phone:"); l6->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l6, 1, 2);
    m_detailPhoneVal = new QLabel("-"); m_detailPhoneVal->setStyleSheet("color:#cbd5e1;");
    fl->addWidget(m_detailPhoneVal, 1, 3);

    QLabel* l7 = new QLabel("ATM Card:"); l7->setStyleSheet("color:#cbd5e1;"); fl->addWidget(l7, 2, 2);
    m_detailAtmCardVal = new QLabel("-"); m_detailAtmCardVal->setStyleSheet("color:#cbd5e1;");
    fl->addWidget(m_detailAtmCardVal, 2, 3);
    
    lay->addWidget(infoCard);
    
    QFrame* servicesCard = new QFrame();
    servicesCard->setStyleSheet("background:#1e293b; border-radius:12px; padding:15px; margin-top:10px;");
    QGridLayout* sl = new QGridLayout(servicesCard);
    
    sl->addWidget(new QLabel("Request Loan:"), 0, 0);
    m_detailLoanAmountInput = new QLineEdit(); m_detailLoanAmountInput->setPlaceholderText("Amount");
    sl->addWidget(m_detailLoanAmountInput, 0, 1);
    sl->addWidget(new QLabel("Months:"), 0, 2);
    m_detailLoanMonthsInput = new QLineEdit(); m_detailLoanMonthsInput->setPlaceholderText("Term");
    sl->addWidget(m_detailLoanMonthsInput, 0, 3);
    QPushButton* btnReqLoan = new QPushButton("Apply (9% EMI)"); btnReqLoan->setObjectName("actionBtn");
    connect(btnReqLoan, &QPushButton::clicked, this, &MainWindow::onDetailRequestLoan);
    sl->addWidget(btnReqLoan, 0, 4);

    sl->addWidget(new QLabel("Pay Loan:"), 1, 0);
    m_detailLoanPayInput = new QLineEdit(); m_detailLoanPayInput->setPlaceholderText("Amount to pay");
    sl->addWidget(m_detailLoanPayInput, 1, 1, 1, 3);
    QPushButton* btnPayLoan = new QPushButton("Pay Loan"); btnPayLoan->setObjectName("actionBtn");
    connect(btnPayLoan, &QPushButton::clicked, this, &MainWindow::onDetailPayLoan);
    sl->addWidget(btnPayLoan, 1, 4);

    sl->addWidget(new QLabel("Link Mobile:"), 2, 0);
    m_detailPhoneInput = new QLineEdit(); m_detailPhoneInput->setPlaceholderText("Phone Number");
    sl->addWidget(m_detailPhoneInput, 2, 1, 1, 3);
    QPushButton* btnLinkPhone = new QPushButton("Link Mobile"); btnLinkPhone->setObjectName("actionBtn");
    connect(btnLinkPhone, &QPushButton::clicked, this, &MainWindow::onDetailLinkMobile);
    sl->addWidget(btnLinkPhone, 2, 4);

    QPushButton* btnIssueAtm = new QPushButton("Issue New ATM Card"); btnIssueAtm->setObjectName("actionBtn");
    connect(btnIssueAtm, &QPushButton::clicked, this, &MainWindow::onDetailIssueAtm);
    sl->addWidget(btnIssueAtm, 3, 0, 1, 5);

    lay->addWidget(servicesCard);
    
    QHBoxLayout* actionLay = new QHBoxLayout();
    m_detailBtnDeposit = new QPushButton("Deposit"); m_detailBtnDeposit->setObjectName("actionBtn");
    m_detailBtnWithdraw = new QPushButton("Withdraw"); m_detailBtnWithdraw->setObjectName("actionBtn");
    m_detailBtnTransfer = new QPushButton("Transfer"); m_detailBtnTransfer->setObjectName("actionBtn");
    m_detailBtnEdit = new QPushButton("Edit Name"); m_detailBtnEdit->setObjectName("actionBtn");
    m_detailBtnDelete = new QPushButton("Delete"); m_detailBtnDelete->setObjectName("dangerBtn");
    
    connect(m_detailBtnDeposit, &QPushButton::clicked, this, &MainWindow::onDetailDeposit);
    connect(m_detailBtnWithdraw, &QPushButton::clicked, this, &MainWindow::onDetailWithdraw);
    connect(m_detailBtnTransfer, &QPushButton::clicked, this, &MainWindow::onDetailTransfer);
    connect(m_detailBtnEdit, &QPushButton::clicked, this, &MainWindow::onDetailEdit);
    connect(m_detailBtnDelete, &QPushButton::clicked, this, &MainWindow::onDetailDeleteAccount);

    actionLay->addWidget(m_detailBtnDeposit);
    actionLay->addWidget(m_detailBtnWithdraw);
    actionLay->addWidget(m_detailBtnTransfer);
    actionLay->addWidget(m_detailBtnEdit);
    actionLay->addStretch();
    actionLay->addWidget(m_detailBtnDelete);
    lay->addLayout(actionLay);
    
    lay->addSpacing(15);
    
    QHBoxLayout* histHeader = new QHBoxLayout();
    QLabel* histLabel = new QLabel("Transaction History");
    histLabel->setStyleSheet("font-size:16px; font-weight:bold; color:#f8fafc;");
    histHeader->addWidget(histLabel);
    histHeader->addStretch();
    QPushButton* refreshBtn = new QPushButton("Refresh"); refreshBtn->setObjectName("actionBtn");
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::onDetailRefresh);
    histHeader->addWidget(refreshBtn);
    lay->addLayout(histHeader);
    
    m_detailHistoryTable = new QTableWidget(0, 5);
    m_detailHistoryTable->setHorizontalHeaderLabels({"Trans ID", "Type", "Amount", "Target Acc", "Date/Time"});
    m_detailHistoryTable->horizontalHeader()->setStretchLastSection(true);
    m_detailHistoryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_detailHistoryTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_detailHistoryTable->setSelectionBehavior(QTableWidget::SelectRows);
    lay->addWidget(m_detailHistoryTable);
    
    return page;
}

QWidget* MainWindow::createApprovalsPage() {
    QWidget* page = new QWidget();
    QVBoxLayout* lay = new QVBoxLayout(page);
    QLabel* t = new QLabel("Pending Approvals"); t->setObjectName("pageTitle"); lay->addWidget(t);
    
    m_approvalsTable = new QTableWidget(0, 5);
    m_approvalsTable->setHorizontalHeaderLabels(QStringList() << "Req ID" << "Account ID" << "Type" << "Amount" << "Date");
    m_approvalsTable->horizontalHeader()->setStretchLastSection(true);
    m_approvalsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_approvalsTable->setEditTriggers(QTableWidget::NoEditTriggers);
    m_approvalsTable->setSelectionBehavior(QTableWidget::SelectRows);
    lay->addWidget(m_approvalsTable);
    
    QHBoxLayout* btnLay = new QHBoxLayout();
    btnLay->addStretch();
    QPushButton* btnApprove = new QPushButton("Approve Selected"); btnApprove->setObjectName("actionBtn");
    btnApprove->setStyleSheet("background:#10b981;");
    QPushButton* btnReject = new QPushButton("Reject Selected"); btnReject->setObjectName("dangerBtn");
    connect(btnApprove, &QPushButton::clicked, this, &MainWindow::onApproveRequest);
    connect(btnReject, &QPushButton::clicked, this, &MainWindow::onRejectRequest);
    btnLay->addWidget(btnApprove);
    btnLay->addWidget(btnReject);
    lay->addLayout(btnLay);
    return page;
}

void MainWindow::refreshAccountTable() {
    QString sortText = m_sortCombo->currentText();
    QString sortBy = "ID";
    bool ascending = true;
    if (sortText.contains("Name")) sortBy = "Name";
    else if (sortText.contains("Balance")) sortBy = "Balance";
    if (sortText.contains("Desc") || sortText.contains("Z-A") || sortText.contains("High-Low")) ascending = false;
    QVector<Account> accounts = m_bank->getAllAccountsSorted(sortBy, ascending);
    QString filterText = m_allAccountsSearchInput ? m_allAccountsSearchInput->text().trimmed().toLower() : "";
    
    QVector<Account> filteredAccounts;
    if (filterText.isEmpty()) {
        filteredAccounts = accounts;
    } else {
        for (const auto& acc : accounts) {
            if (formatId(acc.getAccountId()).contains(filterText) ||
                acc.getName().toLower().contains(filterText)) {
                filteredAccounts.append(acc);
            }
        }
    }
    
    m_accountsTable->setRowCount(filteredAccounts.size());
    for (int i = 0; i < filteredAccounts.size(); i++) {
        m_accountsTable->setItem(i, 0, new QTableWidgetItem(formatId(filteredAccounts[i].getAccountId())));
        m_accountsTable->setItem(i, 1, new QTableWidgetItem(filteredAccounts[i].getName()));
        m_accountsTable->setItem(i, 2, new QTableWidgetItem(formatCurrency(filteredAccounts[i].getBalance())));
    }
}

void MainWindow::onSearch() {
    QString query = m_searchInput->text().trimmed();
    if (query.isEmpty()) { showStatusMessage("Enter an account ID or name.", true); return; }
    m_searchResultsTable->setRowCount(0);
    bool isNum; int id = query.toInt(&isNum);
    Account* acc = isNum ? m_bank->searchAccount(id) : m_bank->searchAccountByName(query);
    if (acc) {
        m_searchResultsTable->setRowCount(1);
        m_searchResultsTable->setItem(0, 0, new QTableWidgetItem(formatId(acc->getAccountId())));
        m_searchResultsTable->setItem(0, 1, new QTableWidgetItem(acc->getName()));
        m_searchResultsTable->setItem(0, 2, new QTableWidgetItem(formatCurrency(acc->getBalance())));
        showStatusMessage("Account found.");
    } else {
        showStatusMessage("Account not found.", true);
    }
}

void MainWindow::onDeleteAccount() {
    int row = m_accountsTable->currentRow();
    if (row < 0) { showStatusMessage("Select an account to delete.", true); return; }
    int id = m_accountsTable->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "Confirm", QString("Delete account #%1?").arg(id)) == QMessageBox::Yes) {
        if (m_bank->deleteAccount(id)) {
            showStatusMessage(QString("Account #%1 deleted.").arg(id));
            refreshAccountTable();
        } else {
            showStatusMessage(m_bank->getLastError(), true);
        }
    }
}

void MainWindow::onEditAccount() {
    QString idStr = m_editIdInput->text().trimmed();
    QString newName = m_editNameInput->text().trimmed();
    if (idStr.isEmpty() || newName.isEmpty()) { showStatusMessage("Please fill all fields.", true); return; }
    if (m_bank->updateAccountName(idStr.toInt(), newName)) {
        showStatusMessage(QString("Account #%1 name updated to '%2'.").arg(idStr, newName));
        m_editIdInput->clear(); m_editNameInput->clear();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onViewHistory() {
    QVector<Transaction> trans = m_bank->getRecentTransactions(1000);
    m_historyTable->setRowCount(trans.size());
    for (int i = 0; i < trans.size(); i++) {
        m_historyTable->setItem(i, 0, new QTableWidgetItem(QString::number(trans[i].getTransactionId())));
        m_historyTable->setItem(i, 1, new QTableWidgetItem(formatId(trans[i].getAccountId())));
        m_historyTable->setItem(i, 2, new QTableWidgetItem(trans[i].typeToString()));
        m_historyTable->setItem(i, 3, new QTableWidgetItem(formatCurrency(trans[i].getAmount())));
        int target = trans[i].getTargetAccountId();
        m_historyTable->setItem(i, 4, new QTableWidgetItem(target > 0 ? formatId(target) : "-"));
        m_historyTable->setItem(i, 5, new QTableWidgetItem(trans[i].getDateTime().toString("yyyy-MM-dd hh:mm")));
    }
    showStatusMessage(QString("Displaying %1 recent transactions.").arg(trans.size()));
}

void MainWindow::onEditTransaction() {
    int row = m_historyTable->currentRow();
    if (row < 0) {
        showStatusMessage("Please select a transaction to edit.", true);
        return;
    }
    int transId = m_historyTable->item(row, 0)->text().toInt();
    showEditTransactionDialog(transId);
}

void MainWindow::onDashboardTransactionEdit(int row, int col) {
    Q_UNUSED(col);
    if (m_currentUser.getRole() != UserRole::ADMIN) return;
    if (row < 0) return;
    int transId = m_recentTransTable->item(row, 0)->text().toInt();
    showEditTransactionDialog(transId);
}

void MainWindow::showEditTransactionDialog(int transId) {
    Transaction tData = m_bank->getDbManager()->getTransaction(transId);
    if (tData.getTransactionId() == -1) {
        showStatusMessage("Transaction not found.", true);
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Transaction #" + QString::number(transId));
    dialog.setMinimumWidth(400);
    QVBoxLayout* lay = new QVBoxLayout(&dialog);

    lay->addWidget(new QLabel("Transaction Type:"));
    QComboBox* typeCombo = new QComboBox();
    typeCombo->addItems({"Deposit", "Withdraw", "Transfer"});
    typeCombo->setCurrentText(tData.typeToString());
    lay->addWidget(typeCombo);

    lay->addWidget(new QLabel("Source Account ID:"));
    QLineEdit* srcInput = new QLineEdit();
    srcInput->setText(QString::number(tData.getAccountId()));
    lay->addWidget(srcInput);

    QLabel* tgtLabel = new QLabel("Target Account ID:");
    QLineEdit* tgtInput = new QLineEdit();
    tgtInput->setText(tData.getTargetAccountId() > 0 ? QString::number(tData.getTargetAccountId()) : "");
    lay->addWidget(tgtLabel);
    lay->addWidget(tgtInput);

    auto updateVisibility = [&]() {
        bool isTransfer = (typeCombo->currentText() == "Transfer");
        tgtLabel->setVisible(isTransfer);
        tgtInput->setVisible(isTransfer);
    };
    connect(typeCombo, &QComboBox::currentTextChanged, updateVisibility);
    updateVisibility();

    lay->addWidget(new QLabel("Amount:"));
    QLineEdit* amtInput = new QLineEdit();
    amtInput->setText(QString::number(tData.getAmount(), 'f', 2));
    lay->addWidget(amtInput);

    QHBoxLayout* btns = new QHBoxLayout();
    QPushButton* cancel = new QPushButton("Cancel");
    QPushButton* save = new QPushButton("Save Changes");
    save->setObjectName("actionBtn");
    btns->addWidget(cancel);
    btns->addWidget(save);
    lay->addLayout(btns);

    connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(save, &QPushButton::clicked, &dialog, &QDialog::accept);

    if (dialog.exec() == QDialog::Accepted) {
        TransactionType type;
        QString typeStr = typeCombo->currentText();
        if (typeStr == "Deposit") type = TransactionType::DEPOSIT;
        else if (typeStr == "Withdraw") type = TransactionType::WITHDRAW;
        else type = TransactionType::TRANSFER;

        double amount = amtInput->text().toDouble();
        int srcId = srcInput->text().toInt();
        int tgtId = type == TransactionType::TRANSFER ? tgtInput->text().toInt() : -1;

        if (m_bank->updateTransactionFull(transId, type, amount, srcId, tgtId)) {
            showStatusMessage("Transaction updated successfully.");
            onViewHistory();
            refreshDashboard();
        } else {
            showStatusMessage(m_bank->getLastError(), true);
        }
    }
}

void MainWindow::onSortChanged(int index) {
    Q_UNUSED(index);
    refreshAccountTable();
}

void MainWindow::onAccountDoubleClicked(int row, int column) {
    Q_UNUSED(column);
    if (row < 0) return;
    int id = m_accountsTable->item(row, 0)->text().toInt();
    showAccountDetail(id);
}

void MainWindow::onApproveRequest() {
    int row = m_approvalsTable->currentRow();
    if(row < 0) { showStatusMessage("Select a request.", true); return; }
    int reqId = m_approvalsTable->item(row, 0)->text().toInt();
    if(m_bank->approveRequest(reqId)) {
        showStatusMessage("Request Approved!");
        showApprovals();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onRejectRequest() {
    int row = m_approvalsTable->currentRow();
    if(row < 0) { showStatusMessage("Select a request.", true); return; }
    int reqId = m_approvalsTable->item(row, 0)->text().toInt();
    if(m_bank->rejectRequest(reqId)) {
        showStatusMessage("Request Rejected.");
        showApprovals();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::showAccountDetail(int accountId) {
    Account* acc = m_bank->searchAccount(accountId);
    if (!acc) {
        showStatusMessage("Account not found.", true);
        return;
    }
    
    m_detailAccountId = accountId;
    m_detailTitleLabel->setText(QString("Account Detail - #%1").arg(accountId));
    
    onDetailRefresh();
    
    m_stackedWidget->setCurrentIndex(11);
    
    if (m_activeButton) m_activeButton->setProperty("active", false);
    m_activeButton = nullptr;
    m_sidebar->style()->unpolish(m_sidebar);
    m_sidebar->style()->polish(m_sidebar);
    m_sidebar->update();
}

void MainWindow::onDetailDeposit() {
    m_depositIdInput->setText(formatId(m_detailAccountId));
    showDeposit();
}

void MainWindow::onDetailWithdraw() {
    m_withdrawIdInput->setText(formatId(m_detailAccountId));
    showWithdraw();
}

void MainWindow::onDetailTransfer() {
    m_transferFromInput->setText(formatId(m_detailAccountId));
    showTransfer();
}

void MainWindow::onDetailEdit() {
    m_editIdInput->setText(formatId(m_detailAccountId));
    showEditAccount();
}

void MainWindow::onDetailViewHistory() {
    onDetailRefresh();
}

void MainWindow::onDetailDeleteAccount() {
    if (QMessageBox::question(this, "Confirm", QString("Delete account #%1?").arg(m_detailAccountId)) == QMessageBox::Yes) {
        if (m_bank->deleteAccount(m_detailAccountId)) {
            showStatusMessage(QString("Account #%1 deleted.").arg(m_detailAccountId));
            showAllAccounts();
        } else {
            showStatusMessage(m_bank->getLastError(), true);
        }
    }
}

void MainWindow::onDetailRefresh() {
    Account* acc = m_bank->searchAccount(m_detailAccountId);
    if (acc) {
        m_detailIdVal->setText(formatId(acc->getAccountId()));
        m_detailNameVal->setText(acc->getName());
        m_detailBalanceVal->setText(formatCurrency(acc->getBalance()));
        m_detailNidVal->setText(acc->getNationalId().isEmpty() ? "N/A" : acc->getNationalId());
        
        m_detailLoanBalanceVal->setText(formatCurrency(acc->getLoanBalance()));
        m_detailPhoneVal->setText(acc->getPhoneNumber().isEmpty() ? "Not Linked" : acc->getPhoneNumber());
        m_detailAtmCardVal->setText(acc->getAtmCardNumber().isEmpty() ? "Not Issued" : acc->getAtmCardNumber());
    }

    QVector<Transaction> trans = m_bank->getAccountTransactions(m_detailAccountId);
    m_detailHistoryTable->setRowCount(trans.size());
    for (int i = 0; i < trans.size(); i++) {
        m_detailHistoryTable->setItem(i, 0, new QTableWidgetItem(QString::number(trans[i].getTransactionId())));
        m_detailHistoryTable->setItem(i, 1, new QTableWidgetItem(trans[i].typeToString()));
        m_detailHistoryTable->setItem(i, 2, new QTableWidgetItem(formatCurrency(trans[i].getAmount())));
        int target = trans[i].getTargetAccountId();
        m_detailHistoryTable->setItem(i, 3, new QTableWidgetItem(target > 0 ? formatId(target) : "-"));
        m_detailHistoryTable->setItem(i, 4, new QTableWidgetItem(trans[i].getDateTime().toString("yyyy-MM-dd hh:mm")));
    }
}

void MainWindow::onDetailRequestLoan() {
    double amount = m_detailLoanAmountInput->text().toDouble();
    int months = m_detailLoanMonthsInput->text().toInt();
    if (amount <= 0 || months <= 0) {
        showStatusMessage("Please enter valid amount and months.", true);
        return;
    }
    if (m_bank->requestLoan(m_detailAccountId, amount, months)) {
        showStatusMessage("Loan approved and funds deposited.");
        m_detailLoanAmountInput->clear();
        m_detailLoanMonthsInput->clear();
        onDetailRefresh();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onDetailPayLoan() {
    double amount = m_detailLoanPayInput->text().toDouble();
    if (amount <= 0) {
        showStatusMessage("Please enter a valid payment amount.", true);
        return;
    }
    if (m_bank->payLoan(m_detailAccountId, amount)) {
        showStatusMessage("Loan payment successful.");
        m_detailLoanPayInput->clear();
        onDetailRefresh();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onDetailIssueAtm() {
    if (m_bank->issueAtmCard(m_detailAccountId)) {
        showStatusMessage("New ATM Card issued successfully!");
        onDetailRefresh();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}

void MainWindow::onDetailLinkMobile() {
    QString phone = m_detailPhoneInput->text();
    if (m_bank->linkMobileBanking(m_detailAccountId, phone)) {
        showStatusMessage("Mobile number linked successfully.");
        m_detailPhoneInput->clear();
        onDetailRefresh();
    } else {
        showStatusMessage(m_bank->getLastError(), true);
    }
}