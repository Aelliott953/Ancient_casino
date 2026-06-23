#include "shutthebox.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QTimer>

ShutTheBox::ShutTheBox(const QString& p1, const QString& p2, int pot, QWidget* parent)
    : QDialog(parent), _p1(p1), _p2(p2), _pot(pot),
      _currentPlayer(0), _roll(0)
{
    _scores[0] = _scores[1] = 0;
    _roundDone[0] = _roundDone[1] = false;
    _tiles.resize(9, true);  // all tiles open (true = open)

    setWindowTitle("Shut the Box — Ancient Casino");
    setMinimumWidth(520);

    auto* root = new QVBoxLayout(this);

    auto* header = new QLabel("~ SHUT THE BOX ~");
    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet("font-size: 22px; font-weight: bold; color: #cfc2a0;");
    root->addWidget(header);

    auto* ruleHint = new QLabel(
        "Each player gets one round. Roll dice, then shut tiles that sum to the roll.\n"
        "Lowest remaining tile sum wins. Shut all 9? Instant win!"
    );
    ruleHint->setAlignment(Qt::AlignCenter);
    ruleHint->setWordWrap(true);
    ruleHint->setStyleSheet("color: #8a8070; font-size: 11px;");
    root->addWidget(ruleHint);

    _scoreLabel = new QLabel;
    _scoreLabel->setAlignment(Qt::AlignCenter);
    _scoreLabel->setStyleSheet("font-size: 13px;");
    root->addWidget(_scoreLabel);

    _statusLabel = new QLabel;
    _statusLabel->setAlignment(Qt::AlignCenter);
    _statusLabel->setStyleSheet("font-size: 14px; color: #cfc2a0; font-weight: bold;");
    root->addWidget(_statusLabel);

    // Tile checkboxes 1-9
    auto* tilesBox    = new QGroupBox("Tiles  (check to shut)");
    auto* tilesLayout = new QHBoxLayout(tilesBox);
    for (int i = 0; i < 9; i++) {
        auto* cb = new QCheckBox(QString::number(i + 1));
        cb->setStyleSheet("font-size: 22px; color: #cfc2a0; font-weight: bold;");
        cb->setEnabled(false);
        _tileBox.append(cb);
        tilesLayout->addWidget(cb);
    }
    root->addWidget(tilesBox);

    _rollLabel = new QLabel("Roll: —");
    _rollLabel->setAlignment(Qt::AlignCenter);
    _rollLabel->setStyleSheet("font-size: 16px; color: #cfc2a0;");
    root->addWidget(_rollLabel);

    auto* btnRow = new QHBoxLayout;
    _rollBtn    = new QPushButton("Roll Dice");
    _confirmBtn = new QPushButton("Shut Selected Tiles");
    _confirmBtn->setEnabled(false);
    connect(_rollBtn,    &QPushButton::clicked, this, &ShutTheBox::doRoll);
    connect(_confirmBtn, &QPushButton::clicked, this, &ShutTheBox::doConfirmSelection);
    btnRow->addWidget(_rollBtn);
    btnRow->addWidget(_confirmBtn);
    root->addLayout(btnRow);

    _logLabel = new QLabel;
    _logLabel->setAlignment(Qt::AlignCenter);
    _logLabel->setStyleSheet("color: #6a6858; font-size: 11px;");
    root->addWidget(_logLabel);

    refreshTiles();
    refreshRollDisplay();
}

void ShutTheBox::refreshTiles() {
    for (int i = 0; i < 9; i++) {
        bool open = _tiles[i];
        _tileBox[i]->setText(open ? QString::number(i + 1) : "✓");
        _tileBox[i]->setStyleSheet(open
            ? "font-size: 22px; color: #cfc2a0; font-weight: bold;"
            : "font-size: 22px; color: #3a5a3a; font-weight: bold;");
        _tileBox[i]->setChecked(false);
        _tileBox[i]->setEnabled(false);  // enabled after roll
    }
}

void ShutTheBox::refreshRollDisplay() {
    QString cur = (_currentPlayer == 0) ? _p1 : _p2;
    _statusLabel->setText(QString("%1's Round").arg(cur));

    int openSum = 0;
    for (int i = 0; i < 9; i++) if (_tiles[i]) openSum += (i + 1);

    QString p1info = QString("%1: %2").arg(_p1).arg(_roundDone[0] ? QString::number(_scores[0]) : "—");
    QString p2info = QString("%1: %2").arg(_p2).arg(_roundDone[1] ? QString::number(_scores[1]) : "—");
    _scoreLabel->setText(QString("<b>%1</b>  |  <b>%2</b>  (lower score wins)").arg(p1info, p2info));

    if (_roll > 0)
        _rollLabel->setText(QString("Rolled: %1  (open tiles sum: %2)").arg(_roll).arg(openSum));
}

void ShutTheBox::doRoll() {
    int d1 = QRandomGenerator::global()->bounded(1, 7);
    int d2 = QRandomGenerator::global()->bounded(1, 7);
    _roll = d1 + d2;
    _logLabel->setText(QString("Rolled %1 + %2 = %3").arg(d1).arg(d2).arg(_roll));

    // Enable open tiles for selection
    for (int i = 0; i < 9; i++) {
        _tileBox[i]->setEnabled(_tiles[i]);
        _tileBox[i]->setChecked(false);
    }

    if (!canFlip()) {
        _logLabel->setText(QString("No valid move for roll %1! Round over.").arg(_roll));
        QTimer::singleShot(800, this, &ShutTheBox::nextPlayer);
        for (int i = 0; i < 9; i++) _tileBox[i]->setEnabled(false);
        _rollBtn->setEnabled(false);
        return;
    }

    _rollBtn->setEnabled(false);
    _confirmBtn->setEnabled(true);
    refreshRollDisplay();
}

void ShutTheBox::doConfirmSelection() {
    int selSum = 0;
    for (int i = 0; i < 9; i++)
        if (_tileBox[i]->isChecked()) selSum += (i + 1);

    if (selSum != _roll) {
        _logLabel->setText(QString("Selected tiles sum to %1, not %2. Try again.").arg(selSum).arg(_roll));
        return;
    }

    // Shut the selected tiles
    for (int i = 0; i < 9; i++) {
        if (_tileBox[i]->isChecked()) _tiles[i] = false;
    }
    refreshTiles();

    // Check if all shut
    bool allShut = true;
    for (int i = 0; i < 9; i++) if (_tiles[i]) { allShut = false; break; }
    if (allShut) {
        _logLabel->setText("ALL TILES SHUT! Perfect score — instant win!");
        _scores[_currentPlayer] = 0;
        _roundDone[_currentPlayer] = true;
        endGame();
        return;
    }

    _confirmBtn->setEnabled(false);
    _rollBtn->setEnabled(true);
    _roll = 0;
    refreshRollDisplay();
}

bool ShutTheBox::canFlip() {
    QVector<int> open;
    for (int i = 0; i < 9; i++) if (_tiles[i]) open.append(i + 1);

    // Try every subset of open tiles to see if any sums to _roll
    int n = open.size();
    for (int mask = 1; mask < (1 << n); mask++) {
        int s = 0;
        for (int b = 0; b < n; b++) if (mask & (1 << b)) s += open[b];
        if (s == _roll) return true;
    }
    return false;
}

void ShutTheBox::nextPlayer() {
    // Record this player's score
    int openSum = 0;
    for (int i = 0; i < 9; i++) if (_tiles[i]) openSum += (i + 1);
    _scores[_currentPlayer] = openSum;
    _roundDone[_currentPlayer] = true;

    if (_currentPlayer == 0 && !_roundDone[1]) {
        // Switch to player 2
        _currentPlayer = 1;
        _tiles.fill(true);
        _roll = 0;
        _rollBtn->setEnabled(true);
        _confirmBtn->setEnabled(false);
        _logLabel->setText(QString("Player 1 scored %1. Now %2's turn!").arg(openSum).arg(_p2));
        refreshTiles();
        refreshRollDisplay();
    } else {
        endGame();
    }
}

void ShutTheBox::endGame() {
    refreshRollDisplay();
    _rollBtn->setEnabled(false);
    _confirmBtn->setEnabled(false);

    QString winner;
    QString msg;

    if (_scores[0] < _scores[1]) {
        winner = _p1;
        msg = QString("%1 wins with score %2 vs %3!").arg(_p1).arg(_scores[0]).arg(_scores[1]);
    } else if (_scores[1] < _scores[0]) {
        winner = _p2;
        msg = QString("%1 wins with score %2 vs %3!").arg(_p2).arg(_scores[1]).arg(_scores[0]);
    } else {
        // Tie — challenger (p1) loses on tie (house rules)
        winner = _p2;
        msg = QString("Tie! %1 wins on tiebreak (challenger loses on tie).").arg(_p2);
    }

    msg += QString("\n\nPot of %1 chips awarded to %2!").arg(_pot * 2).arg(winner);
    QMessageBox::information(this, "Game Over", msg);
    emit gameFinished(winner, _pot);
    accept();
}
