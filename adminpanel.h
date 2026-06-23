#pragma once
#include <QDialog>
#include <QTableWidget>
#include <QLabel>

// Admin panel — accessible only via ADMIN login.
// Shows player reports, game records, and transaction history.
class AdminPanel : public QDialog {
    Q_OBJECT
public:
    explicit AdminPanel(QWidget* parent = nullptr);

private:
    void buildPlayerReport(QWidget* page);
    void buildGameReport(QWidget* page);
    void buildTransactionReport(QWidget* page);

    void populatePlayers(QTableWidget* table);
    void populateGames(QTableWidget* table);
    void populateTransactions(QTableWidget* table);
};
