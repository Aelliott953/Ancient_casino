#include "mainwindow.h"
#include "adminpanel.h"
#include "farklegame.h"
#include "shutthebox.h"
#include "database.h"
#include <QSplitter>
#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QMessageBox>
#include <QDateTime>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Ancient Casino");
    setMinimumSize(900, 620);

    // Central splitter — left and right player panels
    auto* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setHandleWidth(4);
    splitter->setStyleSheet("QSplitter::handle { background-color: #3a3528; }");

    // ---------- Left panel ----------
    auto* leftContainer = new QWidget;
    leftContainer->setStyleSheet("border: none;");
    auto* leftLayout = new QVBoxLayout(leftContainer);
    leftLayout->setContentsMargins(6, 6, 6, 6);

    auto* leftTitle = new QLabel("LEFT SEAT");
    leftTitle->setAlignment(Qt::AlignCenter);
    leftTitle->setStyleSheet("font-size: 11px; color: #5a5848; border: none;");
    leftLayout->addWidget(leftTitle);

    _leftStack  = new QStackedWidget;
    _loginLeft  = new LoginWidget(1);
    _lobbyLeft  = new PlayerLobby(1);
    _leftStack->addWidget(_loginLeft);   // index 0
    _leftStack->addWidget(_lobbyLeft);   // index 1
    leftLayout->addWidget(_leftStack);

    // ---------- Right panel ----------
    auto* rightContainer = new QWidget;
    rightContainer->setStyleSheet("border: none;");
    auto* rightLayout = new QVBoxLayout(rightContainer);
    rightLayout->setContentsMargins(6, 6, 6, 6);

    auto* rightTitle = new QLabel("RIGHT SEAT");
    rightTitle->setAlignment(Qt::AlignCenter);
    rightTitle->setStyleSheet("font-size: 11px; color: #5a5848; border: none;");
    rightLayout->addWidget(rightTitle);

    _rightStack  = new QStackedWidget;
    _loginRight  = new LoginWidget(2);
    _lobbyRight  = new PlayerLobby(2);
    _rightStack->addWidget(_loginRight);  // index 0
    _rightStack->addWidget(_lobbyRight);  // index 1
    rightLayout->addWidget(_rightStack);

    splitter->addWidget(leftContainer);
    splitter->addWidget(rightContainer);
    splitter->setSizes({450, 450});
    setCentralWidget(splitter);

    // Status bar hint
    statusBar()->showMessage(
        "Demo players: alice / bob  (password: pass123)  |  Admin: ADMIN / casino123"
    );
    statusBar()->setStyleSheet("color: #5a5848; background-color: #161410;");

    // ---------- Signal wiring ----------
    connect(_loginLeft,  &LoginWidget::loggedIn,      this, &MainWindow::onP1LoggedIn);
    connect(_loginRight, &LoginWidget::loggedIn,      this, &MainWindow::onP2LoggedIn);
    connect(_loginLeft,  &LoginWidget::adminLoggedIn, this, &MainWindow::onAdminLogin);
    connect(_loginRight, &LoginWidget::adminLoggedIn, this, &MainWindow::onAdminLogin);

    connect(_lobbyLeft,  &PlayerLobby::loggedOut,         this, &MainWindow::onP1LoggedOut);
    connect(_lobbyRight, &PlayerLobby::loggedOut,         this, &MainWindow::onP2LoggedOut);
    connect(_lobbyLeft,  &PlayerLobby::challengeIssued,   this, &MainWindow::onP1Challenge);
    connect(_lobbyRight, &PlayerLobby::challengeIssued,   this, &MainWindow::onP2Challenge);
    connect(_lobbyLeft,  &PlayerLobby::challengeAccepted, this, &MainWindow::onP1Accepted);
    connect(_lobbyRight, &PlayerLobby::challengeAccepted, this, &MainWindow::onP2Accepted);
    connect(_lobbyLeft,  &PlayerLobby::challengeDeclined, this, &MainWindow::onP1Declined);
    connect(_lobbyRight, &PlayerLobby::challengeDeclined, this, &MainWindow::onP2Declined);
}

// ---- Login / logout ----

void MainWindow::onP1LoggedIn(const QString& user) {
    if (_rightStack->currentIndex() == 1 &&
        _lobbyRight->username().toLower() == user.toLower()) {
        _loginLeft->showError("That account is already logged in on the right seat.");
        return;
    }
    _lobbyLeft->setUsername(user);
    _leftStack->setCurrentIndex(1);
}
void MainWindow::onP2LoggedIn(const QString& user) {
    if (_leftStack->currentIndex() == 1 &&
        _lobbyLeft->username().toLower() == user.toLower()) {
        _loginRight->showError("That account is already logged in on the left seat.");
        return;
    }
    _lobbyRight->setUsername(user);
    _rightStack->setCurrentIndex(1);
}
void MainWindow::onP1LoggedOut() {
    resetPendingChallenge();
    _leftStack->setCurrentIndex(0);
}
void MainWindow::onP2LoggedOut() {
    resetPendingChallenge();
    _rightStack->setCurrentIndex(0);
}

void MainWindow::onAdminLogin() {
    AdminPanel dlg(this);
    dlg.exec();
}

// ---- Challenges ----

// P1 challenges P2
void MainWindow::onP1Challenge(const QString& game, int bet) {
    if (_rightStack->currentIndex() != 1) {
        QMessageBox::warning(this, "No Opponent",
            "The right seat player must be logged in to accept a challenge.");
        _lobbyLeft->clearChallenge();
        return;
    }
    _challengeActive = true;
    _challengerSide  = 0;
    _pendingGame     = game;
    _pendingBet      = bet;
    _lobbyRight->showChallenge(_lobbyLeft->username(), game, bet);
}

// P2 challenges P1
void MainWindow::onP2Challenge(const QString& game, int bet) {
    if (_leftStack->currentIndex() != 1) {
        QMessageBox::warning(this, "No Opponent",
            "The left seat player must be logged in to accept a challenge.");
        _lobbyRight->clearChallenge();
        return;
    }
    _challengeActive = true;
    _challengerSide  = 1;
    _pendingGame     = game;
    _pendingBet      = bet;
    _lobbyLeft->showChallenge(_lobbyRight->username(), game, bet);
}

void MainWindow::onP1Accepted() {
    // P1 accepted a challenge from P2
    if (_challengeActive && _challengerSide == 1) {
        launchGame(_pendingGame, _pendingBet);
    }
}
void MainWindow::onP2Accepted() {
    // P2 accepted a challenge from P1
    if (_challengeActive && _challengerSide == 0) {
        launchGame(_pendingGame, _pendingBet);
    }
}
void MainWindow::onP1Declined() {
    QMessageBox::information(this, "Challenge Declined",
        _lobbyLeft->username() + " declined the challenge.");
    resetPendingChallenge();
}
void MainWindow::onP2Declined() {
    QMessageBox::information(this, "Challenge Declined",
        _lobbyRight->username() + " declined the challenge.");
    resetPendingChallenge();
}

void MainWindow::launchGame(const QString& game, int bet) {
    QString p1 = _lobbyLeft->username();
    QString p2 = _lobbyRight->username();

    // Verify both can afford the bet
    auto& db = Database::instance();
    Player* pp1 = db.findPlayer(p1);
    Player* pp2 = db.findPlayer(p2);
    if (!pp1 || !pp2) { resetPendingChallenge(); return; }

    if (pp1->chips < bet || pp2->chips < bet) {
        QMessageBox::warning(this, "Insufficient Chips",
            "One or both players cannot afford the bet.");
        resetPendingChallenge();
        return;
    }

    // Deduct bets upfront
    db.deductChips(p1, bet);
    db.deductChips(p2, bet);

    QDialog* gameDlg = nullptr;
    if (game == "Farkle") {
        auto* fg = new FarkleGame(p1, p2, bet, this);
        connect(fg, &FarkleGame::gameFinished, this, &MainWindow::onGameFinished);
        gameDlg = fg;
    } else {
        auto* sg = new ShutTheBox(p1, p2, bet, this);
        connect(sg, &ShutTheBox::gameFinished, this, &MainWindow::onGameFinished);
        gameDlg = sg;
    }

    gameDlg->exec();
    delete gameDlg;
    resetPendingChallenge();
}

void MainWindow::onGameFinished(const QString& winner, int pot) {
    QString p1 = _lobbyLeft->username();
    QString p2 = _lobbyRight->username();
    QString loser = (winner == p1) ? p2 : p1;

    recordGameResult(winner, loser, _pendingGame, pot);

    // Award pot to winner (both bets already deducted; winner gets 2×)
    Database::instance().addChips(winner, pot * 2);

    _lobbyLeft->clearChallenge();
    _lobbyRight->clearChallenge();

    // Refresh chip displays
    // (ProfileWidget refreshes on open; lobby shows chips via setUsername re-read)
    // Quick workaround: re-set usernames to trigger refresh
    if (_leftStack->currentIndex()  == 1) _lobbyLeft->setUsername(p1);
    if (_rightStack->currentIndex() == 1) _lobbyRight->setUsername(p2);
}

void MainWindow::recordGameResult(const QString& winner, const QString& loser,
                                  const QString& game, int bet)
{
    auto& db = Database::instance();

    db.updateStats(winner, true,  bet);
    db.updateStats(loser,  false, bet);

    Transaction tw, tl;
    tw.id        = db.nextTransactionId();
    tw.player    = winner;
    tw.type      = "WIN";
    tw.amount    = bet;
    tw.game      = game;
    tw.timestamp = QDateTime::currentDateTime();
    db.addTransaction(tw);

    tl.id        = db.nextTransactionId();
    tl.player    = loser;
    tl.type      = "LOSS";
    tl.amount    = bet;
    tl.game      = game;
    tl.timestamp = QDateTime::currentDateTime();
    db.addTransaction(tl);

    GameRecord gr;
    gr.id        = db.nextGameId();
    gr.game      = game;
    gr.player1   = _lobbyLeft->username();
    gr.player2   = _lobbyRight->username();
    gr.winner    = winner;
    gr.pot       = bet;
    gr.timestamp = QDateTime::currentDateTime();
    db.addGameRecord(gr);
}

void MainWindow::resetPendingChallenge() {
    _challengeActive = false;
    _pendingGame.clear();
    _pendingBet = 0;
    _lobbyLeft->clearChallenge();
    _lobbyRight->clearChallenge();
}
