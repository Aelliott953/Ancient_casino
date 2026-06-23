#pragma once
#include "models.h"
#include <QVector>
#include <QCryptographicHash>

class Database {
public:
    static Database& instance() {
        static Database db;
        return db;
    }

    void load();
    void save();

    // Auth / account
    Player*  findPlayer(const QString& username);
    bool     registerPlayer(const QString& username, const QString& password, const QString& email);
    bool     authenticate(const QString& username, const QString& password);
    bool     changePassword(const QString& username, const QString& oldPass, const QString& newPass);
    bool     updateEmail(const QString& username, const QString& email);

    // Chips & stats
    void addChips(const QString& username, int amount);
    bool deductChips(const QString& username, int amount);
    void updateStats(const QString& username, bool won, int amount);

    // Records
    void addTransaction(const Transaction& t);
    void addGameRecord(const GameRecord& r);
    int  nextTransactionId() { return ++_lastTxnId; }
    int  nextGameId()        { return ++_lastGameId; }

    static QString hashPassword(const QString& pw) {
        return QCryptographicHash::hash(pw.toUtf8(), QCryptographicHash::Md5).toHex();
    }

    QVector<Player>      players;
    QVector<Transaction> transactions;
    QVector<GameRecord>  gameRecords;

private:
    Database();
    int _lastTxnId  = 0;
    int _lastGameId = 0;
};
