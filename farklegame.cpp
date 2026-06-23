#include "farklegame.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QRandomGenerator>
#include <algorithm>

static const int WIN_SCORE = 3000;

FarkleGame::FarkleGame(const QString& p1, const QString& p2, int pot, QWidget* parent)
    : QDialog(parent), _p1(p1), _p2(p2), _pot(pot),
      _currentPlayer(0), _turnScore(0), _mustSelect(false), _diceLeft(6)
{
    _scores[0] = 0; _scores[1] = 0;
    _dice.resize(6);
    _kept.resize(6, false);
    _selected.resize(6, false);

    setWindowTitle("Farkle — Ancient Casino");
    setMinimumWidth(500);

    auto* root = new QVBoxLayout(this);

    // Header
    auto* header = new QLabel("~ FARKLE ~");
    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet("font-size: 22px; font-weight: bold; color: #cfc2a0;");
    root->addWidget(header);

    auto* ruleHint = new QLabel("First to 3,000 points wins! Roll, select scoring dice, then roll again or bank.");
    ruleHint->setAlignment(Qt::AlignCenter);
    ruleHint->setWordWrap(true);
    ruleHint->setStyleSheet("color: #8a8070; font-size: 11px;");
    root->addWidget(ruleHint);

    // Score display
    _scoresLabel = new QLabel;
    _scoresLabel->setAlignment(Qt::AlignCenter);
    _scoresLabel->setStyleSheet("font-size: 14px;");
    root->addWidget(_scoresLabel);

    // Status
    _statusLabel = new QLabel;
    _statusLabel->setAlignment(Qt::AlignCenter);
    _statusLabel->setStyleSheet("font-size: 13px; color: #cfc2a0;");
    root->addWidget(_statusLabel);

    // Dice area
    auto* diceBox    = new QGroupBox("Dice  (check to keep for scoring)");
    auto* diceLayout = new QHBoxLayout(diceBox);
    for (int i = 0; i < 6; i++) {
        _diceCheck[i] = new QCheckBox("?");
        _diceCheck[i]->setStyleSheet("font-size: 28px; color: #cfc2a0;");
        _diceCheck[i]->setEnabled(false);
        diceLayout->addWidget(_diceCheck[i]);
    }
    root->addWidget(diceBox);

    // Turn score
    _turnScoreLabel = new QLabel("Turn score: 0");
    _turnScoreLabel->setAlignment(Qt::AlignCenter);
    _turnScoreLabel->setStyleSheet("font-size: 13px; color: #8a8070;");
    root->addWidget(_turnScoreLabel);

    // Buttons
    auto* btnRow = new QHBoxLayout;
    _rollBtn = new QPushButton("Roll Dice");
    _bankBtn = new QPushButton("Bank Points");
    _bankBtn->setEnabled(false);
    connect(_rollBtn, &QPushButton::clicked, this, &FarkleGame::doRoll);
    connect(_bankBtn, &QPushButton::clicked, this, &FarkleGame::doBank);
    btnRow->addWidget(_rollBtn);
    btnRow->addWidget(_bankBtn);
    root->addLayout(btnRow);

    // Scoring hint
    auto* hintBox = new QGroupBox("Quick Scoring Guide");
    auto* hintLayout = new QVBoxLayout(hintBox);
    auto* hint = new QLabel(
        "Single 1 = 100 pts  |  Single 5 = 50 pts\n"
        "Three 1s = 1000 pts  |  Three Xs = X×100 pts\n"
        "Straight (1-6) = 1500 pts  |  Three Pairs = 1500 pts\n"
        "Hot Dice: score all 6? Roll all 6 again!"
    );
    hint->setStyleSheet("color: #8a8070; font-size: 11px;");
    hintLayout->addWidget(hint);
    root->addWidget(hintBox);

    // Log
    _logLabel = new QLabel;
    _logLabel->setAlignment(Qt::AlignCenter);
    _logLabel->setStyleSheet("color: #6a6858; font-size: 11px;");
    root->addWidget(_logLabel);

    updateUI();
}

QString dieFace(int v) {
    // Unicode dice faces
    const QString faces[] = {"", "⚀","⚁","⚂","⚃","⚄","⚅"};
    return (v >= 1 && v <= 6) ? faces[v] : "?";
}

void FarkleGame::updateUI() {
    QString p1Score = QString("%1: %2").arg(_p1).arg(_scores[0]);
    QString p2Score = QString("%1: %2").arg(_p2).arg(_scores[1]);
    _scoresLabel->setText(QString("<b>%1</b>  |  <b>%2</b>  (need %3)")
                          .arg(p1Score, p2Score).arg(WIN_SCORE));

    QString cur = (_currentPlayer == 0) ? _p1 : _p2;
    _statusLabel->setText(QString("%1's turn").arg(cur));
    _turnScoreLabel->setText(QString("Turn score: %1").arg(_turnScore));
}

void FarkleGame::doRoll() {
    // If _mustSelect, user must have selected some dice first
    if (_mustSelect) {
        int sel = scoreSelected();
        if (sel == 0) {
            _logLabel->setText("Select at least one scoring die before re-rolling!");
            return;
        }
        _turnScore += sel;
        // Lock selected dice as kept
        for (int i = 0; i < 6; i++) {
            if (_diceCheck[i]->isChecked() && !_kept[i]) {
                _kept[i] = true;
                _diceCheck[i]->setEnabled(false);
                _diceCheck[i]->setStyleSheet("font-size: 28px; color: #6a6a58;");
            }
        }
        _mustSelect = false;
    }

    // Count free dice (not kept)
    int free = 0;
    for (int i = 0; i < 6; i++) if (!_kept[i]) free++;

    // Hot dice: all 6 were kept → reset and roll all 6
    if (free == 0) {
        _logLabel->setText("HOT DICE! Roll all 6 again!");
        _kept.fill(false);
        _selected.fill(false);
        for (int i = 0; i < 6; i++) {
            _diceCheck[i]->setChecked(false);
            _diceCheck[i]->setStyleSheet("font-size: 28px; color: #cfc2a0;");
        }
        free = 6;
    }

    // Roll free dice
    for (int i = 0; i < 6; i++) {
        if (!_kept[i]) {
            _dice[i] = QRandomGenerator::global()->bounded(1, 7);
            _selected[i] = false;
            _diceCheck[i]->setChecked(false);
        }
    }
    updateDiceDisplay();

    // Check for farkle (no scoring dice in the free ones)
    QVector<int> freeDice;
    for (int i = 0; i < 6; i++) if (!_kept[i]) freeDice.append(_dice[i]);

    if (!hasScoringDice(freeDice)) {
        _logLabel->setText("FARKLE! No scoring dice. Turn score lost!");
        _turnScore = 0;
        endTurn();
        return;
    }

    _mustSelect = true;
    _rollBtn->setText("Keep Selected & Roll Again");
    _bankBtn->setEnabled(true);
    for (int i = 0; i < 6; i++) {
        if (!_kept[i]) _diceCheck[i]->setEnabled(true);
    }
    updateUI();
}

void FarkleGame::updateDiceDisplay() {
    for (int i = 0; i < 6; i++) {
        if (_kept[i]) {
            _diceCheck[i]->setText(dieFace(_dice[i]) + "*");
        } else {
            _diceCheck[i]->setText(dieFace(_dice[i]));
        }
    }
}

void FarkleGame::doBank() {
    if (_mustSelect) {
        int sel = scoreSelected();
        if (sel == 0) {
            _logLabel->setText("Select at least one scoring die before banking!");
            return;
        }
        _turnScore += sel;
    }

    if (_turnScore == 0) {
        _logLabel->setText("Nothing to bank!");
        return;
    }

    _scores[_currentPlayer] += _turnScore;
    _logLabel->setText(QString("Banked %1 points!").arg(_turnScore));

    if (_scores[_currentPlayer] >= WIN_SCORE) {
        endGame((_currentPlayer == 0) ? _p1 : _p2);
        return;
    }

    endTurn();
}

void FarkleGame::endTurn() {
    _currentPlayer = 1 - _currentPlayer;
    _turnScore = 0;
    _mustSelect = false;
    _kept.fill(false);
    _selected.fill(false);
    for (int i = 0; i < 6; i++) {
        _diceCheck[i]->setChecked(false);
        _diceCheck[i]->setEnabled(false);
        _diceCheck[i]->setText("?");
        _diceCheck[i]->setStyleSheet("font-size: 28px; color: #cfc2a0;");
    }
    _rollBtn->setText("Roll Dice");
    _bankBtn->setEnabled(false);
    updateUI();
}

void FarkleGame::endGame(const QString& winner) {
    QMessageBox::information(this, "Game Over",
        QString("%1 wins with %2 points!\nPot of %3 chips awarded!")
        .arg(winner).arg(_scores[(_currentPlayer)])
        .arg(_pot * 2));
    emit gameFinished(winner, _pot);
    accept();
}

// Score all currently selected (checked, non-kept) dice
int FarkleGame::scoreSelected() {
    QVector<int> selDice;
    for (int i = 0; i < 6; i++) {
        if (!_kept[i] && _diceCheck[i]->isChecked())
            selDice.append(_dice[i]);
    }
    return scoreDice(selDice);
}

// Check if any scoring combination exists in this set of dice
bool FarkleGame::hasScoringDice(const QVector<int>& dice) {
    if (dice.isEmpty()) return false;
    for (int v : dice) if (v == 1 || v == 5) return true;
    // Check three of a kind
    int count[7] = {};
    for (int v : dice) count[v]++;
    for (int f = 1; f <= 6; f++) if (count[f] >= 3) return true;
    // Straight 1-6
    if (dice.size() == 6) {
        bool straight = true;
        for (int f = 1; f <= 6; f++) if (count[f] != 1) { straight = false; break; }
        if (straight) return true;
        // Three pairs
        int pairs = 0;
        for (int f = 1; f <= 6; f++) if (count[f] == 2) pairs++;
        if (pairs == 3) return true;
    }
    return false;
}

// Score a set of dice (greedy: straight/three-pairs first, then triples, then singles)
int FarkleGame::scoreDice(const QVector<int>& dice) {
    if (dice.isEmpty()) return 0;
    int count[7] = {};
    for (int v : dice) count[v]++;

    int score = 0;

    // Straight 1-6 (all 6 dice)
    if (dice.size() == 6) {
        bool straight = true;
        for (int f = 1; f <= 6; f++) if (count[f] != 1) { straight = false; break; }
        if (straight) return 1500;
        // Three pairs
        int pairs = 0;
        for (int f = 1; f <= 6; f++) if (count[f] == 2) pairs++;
        if (pairs == 3) return 1500;
    }

    // Three or more of a kind
    for (int f = 1; f <= 6; f++) {
        if (count[f] >= 3) {
            int base = (f == 1) ? 1000 : f * 100;
            score += base;
            count[f] -= 3;
        }
    }
    // Remaining singles
    score += count[1] * 100;
    score += count[5] * 50;

    return score;
}
