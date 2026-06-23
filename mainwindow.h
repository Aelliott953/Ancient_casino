#pragma once
#include <QMainWindow>
#include <QSplitter>
#include <QStackedWidget>
#include "loginwidget.h"
#include "playerlobby.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onP1LoggedIn(const QString& user);
    void onP2LoggedIn(const QString& user);
    void onP1LoggedOut();
    void onP2LoggedOut();
    void onAdminLogin();          // from either panel
    void onP1Challenge(const QString& game, int bet);
    void onP2Challenge(const QString& game, int bet);
    void onP1Accepted();
    void onP2Accepted();
    void onP1Declined();
    void onP2Declined();
    void onGameFinished(const QString& winner, int pot);

private:
    void launchGame(const QString& game, int bet);
    void recordGameResult(const QString& winner, const QString& loser,
                          const QString& game, int bet);
    void resetPendingChallenge();

    // Left panel widgets
    QStackedWidget* _leftStack;   // 0=login  1=lobby
    LoginWidget*    _loginLeft;
    PlayerLobby*    _lobbyLeft;

    // Right panel widgets
    QStackedWidget* _rightStack;
    LoginWidget*    _loginRight;
    PlayerLobby*    _lobbyRight;

    // Pending challenge state
    int     _challengerSide;  // 0 = left challenged, 1 = right challenged
    QString _pendingGame;
    int     _pendingBet = 0;
    bool    _challengeActive = false;
};
