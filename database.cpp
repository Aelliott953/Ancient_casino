#include "database.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>

static QString dataFilePath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
           + "/casino_data.json";
}

Database::Database() {
    load();
}

void Database::load() {
    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    if (!dir.exists()) dir.mkpath(".");

    QFile file(dataFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        // First run — seed default data
        Player admin;
        admin.username     = "ADMIN";
        admin.passwordHash = hashPassword("casino123");
        admin.chips        = 999999;
        admin.email        = "admin@ancient.casino";
        players.append(admin);

        Player p1;
        p1.username     = "alice";
        p1.passwordHash = hashPassword("pass123");
        p1.chips        = 1000;
        p1.email        = "alice@demo.com";
        players.append(p1);

        Player p2;
        p2.username     = "bob";
        p2.passwordHash = hashPassword("pass123");
        p2.chips        = 1000;
        p2.email        = "bob@demo.com";
        players.append(p2);

        save();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    if (doc.isNull()) return;

    QJsonObject root = doc.object();
    _lastTxnId  = root["lastTxnId"].toInt(0);
    _lastGameId = root["lastGameId"].toInt(0);

    for (auto pv : root["players"].toArray()) {
        QJsonObject o = pv.toObject();
        Player p;
        p.username     = o["username"].toString();
        p.passwordHash = o["passwordHash"].toString();
        p.chips        = o["chips"].toInt(1000);
        p.email        = o["email"].toString();
        QJsonObject s  = o["stats"].toObject();
        p.stats.gamesPlayed   = s["gamesPlayed"].toInt();
        p.stats.gamesWon      = s["gamesWon"].toInt();
        p.stats.totalWinnings = s["totalWinnings"].toInt();
        p.stats.totalLosses   = s["totalLosses"].toInt();
        players.append(p);
    }

    for (auto tv : root["transactions"].toArray()) {
        QJsonObject o = tv.toObject();
        Transaction t;
        t.id        = o["id"].toInt();
        t.player    = o["player"].toString();
        t.type      = o["type"].toString();
        t.amount    = o["amount"].toInt();
        t.game      = o["game"].toString();
        t.timestamp = QDateTime::fromString(o["timestamp"].toString(), Qt::ISODate);
        transactions.append(t);
    }

    for (auto gv : root["gameRecords"].toArray()) {
        QJsonObject o = gv.toObject();
        GameRecord r;
        r.id        = o["id"].toInt();
        r.game      = o["game"].toString();
        r.player1   = o["player1"].toString();
        r.player2   = o["player2"].toString();
        r.winner    = o["winner"].toString();
        r.pot       = o["pot"].toInt();
        r.timestamp = QDateTime::fromString(o["timestamp"].toString(), Qt::ISODate);
        gameRecords.append(r);
    }
}

void Database::save() {
    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    if (!dir.exists()) dir.mkpath(".");

    QJsonObject root;
    root["lastTxnId"]  = _lastTxnId;
    root["lastGameId"] = _lastGameId;

    QJsonArray pArr;
    for (const auto& p : players) {
        QJsonObject o;
        o["username"]     = p.username;
        o["passwordHash"] = p.passwordHash;
        o["chips"]        = p.chips;
        o["email"]        = p.email;
        QJsonObject s;
        s["gamesPlayed"]   = p.stats.gamesPlayed;
        s["gamesWon"]      = p.stats.gamesWon;
        s["totalWinnings"] = p.stats.totalWinnings;
        s["totalLosses"]   = p.stats.totalLosses;
        o["stats"] = s;
        pArr.append(o);
    }
    root["players"] = pArr;

    QJsonArray tArr;
    for (const auto& t : transactions) {
        QJsonObject o;
        o["id"]        = t.id;
        o["player"]    = t.player;
        o["type"]      = t.type;
        o["amount"]    = t.amount;
        o["game"]      = t.game;
        o["timestamp"] = t.timestamp.toString(Qt::ISODate);
        tArr.append(o);
    }
    root["transactions"] = tArr;

    QJsonArray gArr;
    for (const auto& r : gameRecords) {
        QJsonObject o;
        o["id"]        = r.id;
        o["game"]      = r.game;
        o["player1"]   = r.player1;
        o["player2"]   = r.player2;
        o["winner"]    = r.winner;
        o["pot"]       = r.pot;
        o["timestamp"] = r.timestamp.toString(Qt::ISODate);
        gArr.append(o);
    }
    root["gameRecords"] = gArr;

    QFile file(dataFilePath());
    if (file.open(QIODevice::WriteOnly))
        file.write(QJsonDocument(root).toJson());
}

Player* Database::findPlayer(const QString& username) {
    for (auto& p : players)
        if (p.username.toLower() == username.toLower()) return &p;
    return nullptr;
}

bool Database::registerPlayer(const QString& username, const QString& password, const QString& email) {
    if (username.trimmed().isEmpty() || password.length() < 4) return false;
    if (findPlayer(username)) return false;
    Player p;
    p.username     = username.trimmed();
    p.passwordHash = hashPassword(password);
    p.chips        = 1000;
    p.email        = email.trimmed();
    players.append(p);
    save();
    return true;
}

bool Database::authenticate(const QString& username, const QString& password) {
    Player* p = findPlayer(username);
    if (!p) return false;
    return p->passwordHash == hashPassword(password);
}

bool Database::changePassword(const QString& username, const QString& oldPass, const QString& newPass) {
    Player* p = findPlayer(username);
    if (!p) return false;
    if (p->passwordHash != hashPassword(oldPass)) return false;
    if (newPass.length() < 4) return false;
    p->passwordHash = hashPassword(newPass);
    save();
    return true;
}

bool Database::updateEmail(const QString& username, const QString& email) {
    Player* p = findPlayer(username);
    if (!p) return false;
    p->email = email.trimmed();
    save();
    return true;
}

void Database::addChips(const QString& username, int amount) {
    Player* p = findPlayer(username);
    if (p) { p->chips += amount; save(); }
}

bool Database::deductChips(const QString& username, int amount) {
    Player* p = findPlayer(username);
    if (!p || p->chips < amount) return false;
    p->chips -= amount;
    save();
    return true;
}

void Database::updateStats(const QString& username, bool won, int amount) {
    Player* p = findPlayer(username);
    if (!p) return;
    p->stats.gamesPlayed++;
    if (won) {
        p->stats.gamesWon++;
        p->stats.totalWinnings += amount;
    } else {
        p->stats.totalLosses += amount;
    }
    save();
}

void Database::addTransaction(const Transaction& t) {
    transactions.append(t);
    save();
}

void Database::addGameRecord(const GameRecord& r) {
    gameRecords.append(r);
    save();
}
