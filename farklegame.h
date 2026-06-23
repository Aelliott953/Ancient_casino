#pragma once
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVector>
#include <QCheckBox>

// Two-player Farkle.
// Players take turns rolling 6 dice and banking points.
// First player to reach 10,000 wins.
// Scoring: 1=100, 5=50, three-of-a-kind = face*100 (1s=1000),
//          straight 1-6=1500, three pairs=1500.
class FarkleGame : public QDialog {
    Q_OBJECT
public:
    FarkleGame(const QString& p1, const QString& p2, int pot, QWidget* parent = nullptr);

signals:
    void gameFinished(const QString& winner, int pot);

private slots:
    void doRoll();
    void doBank();

private:
    void setupDice();
    void updateDiceDisplay();
    void updateUI();
    void endTurn();
    void endGame(const QString& winner);

    int  scoreDice(const QVector<int>& dice);
    bool hasScoringDice(const QVector<int>& dice);
    int  scoreSelected();

    QString      _p1, _p2;
    int          _pot;
    int          _currentPlayer; // 0 or 1
    int          _scores[2];

    int          _turnScore;
    QVector<int> _dice;         // current roll values (6 dice)
    QVector<bool>_kept;         // locked (banked this turn) dice
    QVector<bool>_selected;     // selected for scoring this roll
    bool         _mustSelect;   // true after roll, must select before re-rolling
    int          _diceLeft;     // how many dice are in play

    // UI
    QLabel*      _statusLabel;
    QLabel*      _scoresLabel;
    QLabel*      _turnScoreLabel;
    QCheckBox*   _diceCheck[6];
    QPushButton* _rollBtn;
    QPushButton* _bankBtn;
    QLabel*      _logLabel;
};
