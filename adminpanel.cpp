#include "adminpanel.h"
#include "database.h"
#include <QVBoxLayout>
#include <QTabWidget>
#include <QHeaderView>
#include <QPushButton>

AdminPanel::AdminPanel(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Admin Panel — Ancient Casino");
    setMinimumSize(700, 500);

    auto* root = new QVBoxLayout(this);

    auto* header = new QLabel("~ ADMINISTRATOR PANEL ~");
    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet("font-size: 20px; font-weight: bold; color: #cfc2a0;");
    root->addWidget(header);

    auto* tabs = new QTabWidget;

    // Player report tab
    auto* playerPage = new QWidget;
    buildPlayerReport(playerPage);
    tabs->addTab(playerPage, "Player Report");

    // Game report tab
    auto* gamePage = new QWidget;
    buildGameReport(gamePage);
    tabs->addTab(gamePage, "Game Report");

    // Transaction report tab
    auto* txnPage = new QWidget;
    buildTransactionReport(txnPage);
    tabs->addTab(txnPage, "Transaction Report");

    root->addWidget(tabs);

    auto* closeBtn = new QPushButton("Close Admin Panel");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    root->addWidget(closeBtn);
}

static QTableWidget* makeTable(const QStringList& headers) {
    auto* t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->horizontalHeader()->setStretchLastSection(true);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->verticalHeader()->setVisible(false);
    return t;
}

static void addRow(QTableWidget* t, const QStringList& values) {
    int row = t->rowCount();
    t->insertRow(row);
    for (int c = 0; c < values.size() && c < t->columnCount(); c++) {
        t->setItem(row, c, new QTableWidgetItem(values[c]));
    }
}

void AdminPanel::buildPlayerReport(QWidget* page) {
    auto* layout = new QVBoxLayout(page);
    auto* table  = makeTable({"Username", "Email", "Chips", "Games", "Wins", "Win%", "Winnings", "Losses"});
    populatePlayers(table);
    layout->addWidget(table);
}

void AdminPanel::buildGameReport(QWidget* page) {
    auto* layout = new QVBoxLayout(page);
    auto* table  = makeTable({"#", "Game", "Player 1", "Player 2", "Winner", "Pot", "Date"});
    populateGames(table);
    layout->addWidget(table);
}

void AdminPanel::buildTransactionReport(QWidget* page) {
    auto* layout = new QVBoxLayout(page);
    auto* table  = makeTable({"#", "Player", "Type", "Amount", "Game", "Timestamp"});
    populateTransactions(table);
    layout->addWidget(table);
}

void AdminPanel::populatePlayers(QTableWidget* table) {
    auto& db = Database::instance();
    for (const auto& p : db.players) {
        if (p.username.toUpper() == "ADMIN") continue;
        double winPct = p.stats.gamesPlayed > 0
                        ? 100.0 * p.stats.gamesWon / p.stats.gamesPlayed : 0.0;
        addRow(table, {
            p.username,
            p.email.isEmpty() ? "—" : p.email,
            QString::number(p.chips),
            QString::number(p.stats.gamesPlayed),
            QString::number(p.stats.gamesWon),
            QString::number(winPct, 'f', 1) + "%",
            QString::number(p.stats.totalWinnings),
            QString::number(p.stats.totalLosses)
        });
    }
}

void AdminPanel::populateGames(QTableWidget* table) {
    auto& db = Database::instance();
    for (const auto& r : db.gameRecords) {
        addRow(table, {
            QString::number(r.id),
            r.game,
            r.player1,
            r.player2,
            r.winner,
            QString::number(r.pot),
            r.timestamp.toString("yyyy-MM-dd hh:mm")
        });
    }
}

void AdminPanel::populateTransactions(QTableWidget* table) {
    auto& db = Database::instance();
    for (const auto& t : db.transactions) {
        addRow(table, {
            QString::number(t.id),
            t.player,
            t.type,
            QString::number(t.amount),
            t.game,
            t.timestamp.toString("yyyy-MM-dd hh:mm")
        });
    }
}
