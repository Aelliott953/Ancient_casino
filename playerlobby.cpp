#include "playerlobby.h"
#include "database.h"
#include "profilewidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QGridLayout>
#include <QSpinBox>
#include <QLabel>
#include <QDateTime>

PlayerLobby::PlayerLobby(int playerNumber, QWidget* parent)
    : QWidget(parent), _playerNum(playerNumber)
{
    auto* root = new QVBoxLayout(this);
    root->setSpacing(10);

    // Header
    _nameLabel = new QLabel;
    _nameLabel->setAlignment(Qt::AlignCenter);
    _nameLabel->setStyleSheet("font-size: 17px; font-weight: bold; color: #cfc2a0;");
    root->addWidget(_nameLabel);

    _chipsLabel = new QLabel;
    _chipsLabel->setAlignment(Qt::AlignCenter);
    _chipsLabel->setStyleSheet("font-size: 13px; color: #8a8070;");
    root->addWidget(_chipsLabel);

    root->addSpacing(6);

    // Incoming challenge box (hidden until a challenge arrives)
    _challengeBox = new QGroupBox("-- Incoming Challenge --");
    _challengeBox->setStyleSheet("QGroupBox { border: 2px solid #8a8070; color: #cfc2a0; }");
    auto* cLayout = new QVBoxLayout(_challengeBox);
    _challengeLabel = new QLabel;
    _challengeLabel->setAlignment(Qt::AlignCenter);
    _challengeLabel->setWordWrap(true);
    cLayout->addWidget(_challengeLabel);
    auto* btnRow = new QHBoxLayout;
    _acceptBtn  = new QPushButton("Accept");
    _declineBtn = new QPushButton("Decline");
    _acceptBtn->setStyleSheet("background-color: #004400;");
    _declineBtn->setStyleSheet("background-color: #3a1010;");
    connect(_acceptBtn,  &QPushButton::clicked, this, &PlayerLobby::doAccept);
    connect(_declineBtn, &QPushButton::clicked, this, &PlayerLobby::doDecline);
    btnRow->addWidget(_acceptBtn);
    btnRow->addWidget(_declineBtn);
    cLayout->addLayout(btnRow);
    _challengeBox->setVisible(false);
    root->addWidget(_challengeBox);

    // Challenge issue section
    auto* issueBox  = new QGroupBox("Challenge Opponent");
    auto* issueForm = new QFormLayout(issueBox);

    _gameCombo = new QComboBox;
    _gameCombo->addItem("Farkle");
    _gameCombo->addItem("Shut the Box");
    issueForm->addRow("Game:", _gameCombo);

    _betSpin = new QSpinBox;
    _betSpin->setRange(10, 10000);
    _betSpin->setValue(100);
    _betSpin->setSingleStep(50);
    issueForm->addRow("Bet (chips):", _betSpin);

    _challengeBtn = new QPushButton("Issue Challenge");
    connect(_challengeBtn, &QPushButton::clicked, this, &PlayerLobby::doIssueChallenge);
    issueForm->addRow(_challengeBtn);

    root->addWidget(issueBox);

    // Account buttons
    auto* profileBtn = new QPushButton("View Profile / Stats");
    connect(profileBtn, &QPushButton::clicked, this, &PlayerLobby::doProfile);
    root->addWidget(profileBtn);

    auto* depositBtn = new QPushButton("Deposit Chips");
    depositBtn->setStyleSheet("background-color: #0e2a0e; border: 1px solid #2a5a2a;");
    connect(depositBtn, &QPushButton::clicked, this, &PlayerLobby::doDeposit);
    root->addWidget(depositBtn);

    auto* logoutBtn = new QPushButton("Log Out");
    logoutBtn->setStyleSheet("background-color: #3a1010; border: 1px solid #6a2828;");
    connect(logoutBtn, &QPushButton::clicked, this, &PlayerLobby::doLogout);
    root->addWidget(logoutBtn);

    root->addStretch();
}

void PlayerLobby::setUsername(const QString& username) {
    _username = username;
    _nameLabel->setText(QString("Player %1: %2").arg(_playerNum).arg(username));
    updateChipsDisplay();
    clearChallenge();
    _challengeBtn->setEnabled(true);
}

void PlayerLobby::updateChipsDisplay() {
    Player* p = Database::instance().findPlayer(_username);
    if (p) _chipsLabel->setText(QString("Chips: %1").arg(p->chips));
}

void PlayerLobby::showChallenge(const QString& fromUser, const QString& game, int bet) {
    _challengeLabel->setText(
        QString("%1 challenges you to\n%2\nfor %3 chips!").arg(fromUser, game).arg(bet)
    );
    _challengeBox->setVisible(true);
    _challengeBtn->setEnabled(false);  // can't issue while receiving
}

void PlayerLobby::clearChallenge() {
    _challengeBox->setVisible(false);
    _challengeBtn->setEnabled(true);
}

void PlayerLobby::doIssueChallenge() {
    Player* p = Database::instance().findPlayer(_username);
    if (!p) return;

    int bet = _betSpin->value();
    if (p->chips < bet) {
        QMessageBox::warning(this, "Not enough chips",
            QString("You only have %1 chips but the bet is %2.").arg(p->chips).arg(bet));
        return;
    }
    emit challengeIssued(_gameCombo->currentText(), bet);
    _challengeBtn->setEnabled(false);
}

void PlayerLobby::doAccept()  { clearChallenge(); emit challengeAccepted(); }
void PlayerLobby::doDecline() { clearChallenge(); emit challengeDeclined(); }

void PlayerLobby::doProfile() {
    ProfileWidget dlg(_username, this);
    dlg.exec();
    updateChipsDisplay();
}

void PlayerLobby::doDeposit() {
    auto* dlg = new QDialog(this);
    dlg->setWindowTitle("Deposit Chips");
    dlg->setMinimumWidth(320);

    auto* layout = new QVBoxLayout(dlg);

    auto* heading = new QLabel("~ Cashier's Window ~");
    heading->setAlignment(Qt::AlignCenter);
    heading->setStyleSheet("font-size: 16px; font-weight: bold; color: #cfc2a0;");
    layout->addWidget(heading);

    auto* note = new QLabel("Select a preset amount or enter a custom value.");
    note->setAlignment(Qt::AlignCenter);
    note->setWordWrap(true);
    note->setStyleSheet("color: #8a8070; font-size: 11px;");
    layout->addWidget(note);

    layout->addSpacing(8);

    // Preset buttons in a 2×3 grid
    auto* grid = new QGridLayout;
    const int presets[] = { 100, 250, 500, 1000, 2500, 5000 };
    auto* spinBox = new QSpinBox;   // defined here so lambdas can reference it

    for (int i = 0; i < 6; i++) {
        int amount = presets[i];
        auto* btn = new QPushButton(QString("+%1 chips").arg(amount));
        btn->setStyleSheet("font-size: 12px; padding: 8px;");
        connect(btn, &QPushButton::clicked, dlg, [spinBox, amount]() {
            spinBox->setValue(amount);
        });
        grid->addWidget(btn, i / 2, i % 2);
    }
    layout->addLayout(grid);

    layout->addSpacing(8);

    // Custom amount row
    auto* customRow = new QHBoxLayout;
    auto* customLabel = new QLabel("Custom amount:");
    spinBox->setRange(1, 100000);
    spinBox->setValue(100);
    spinBox->setSingleStep(50);
    customRow->addWidget(customLabel);
    customRow->addWidget(spinBox);
    layout->addLayout(customRow);

    layout->addSpacing(6);

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Deposit");
    connect(buttons, &QDialogButtonBox::accepted, dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, dlg, &QDialog::reject);
    layout->addWidget(buttons);

    if (dlg->exec() != QDialog::Accepted) { delete dlg; return; }

    int amount = spinBox->value();
    delete dlg;

    Database::instance().addChips(_username, amount);

    Transaction t;
    t.id        = Database::instance().nextTransactionId();
    t.player    = _username;
    t.type      = "DEPOSIT";
    t.amount    = amount;
    t.game      = "—";
    t.timestamp = QDateTime::currentDateTime();
    Database::instance().addTransaction(t);

    updateChipsDisplay();

    QMessageBox::information(this, "Deposit Successful",
        QString("%1 chips have been added to your account!").arg(amount));
}

void PlayerLobby::doLogout() {
    auto r = QMessageBox::question(this, "Log Out", "Are you sure you want to log out?");
    if (r == QMessageBox::Yes) {
        clearChallenge();
        emit loggedOut();
    }
}
