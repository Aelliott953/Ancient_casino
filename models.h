#pragma once
#include <QString>
#include <QDateTime>

struct PlayerStats {
    int gamesPlayed    = 0;
    int gamesWon       = 0;
    int totalWinnings  = 0;
    int totalLosses    = 0;
};

struct Player {
    QString     username;
    QString     passwordHash;
    int         chips = 1000;
    QString     email;
    PlayerStats stats;
};

struct Transaction {
    int      id     = 0;
    QString  player;
    QString  type;      // "WIN" or "LOSS"
    int      amount = 0;
    QString  game;
    QDateTime timestamp;
};

struct GameRecord {
    int      id      = 0;
    QString  game;
    QString  player1;
    QString  player2;
    QString  winner;
    int      pot     = 0;
    QDateTime timestamp;
};
