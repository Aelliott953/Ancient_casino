#pragma once
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVector>
#include <QCheckBox>

// Two-player Shut the Box (medieval tavern game).
// Each player gets one full round. Roll two dice, flip down any open
// tiles that sum to the total. Score = sum of remaining open tiles.
// Lowest score wins. If all tiles are shut, that player instantly wins.
class ShutTheBox : public QDialog {
    Q_OBJECT
public:
    ShutTheBox(const QString& p1, const QString& p2, int pot, QWidget* parent = nullptr);

signals:
    void gameFinished(const QString& winner, int pot);

private slots:
    void doRoll();
    void doConfirmSelection();

private:
    void refreshTiles();
    void refreshRollDisplay();
    bool canFlip();
    bool subsetSumsTo(QVector<int> open, int target, QVector<bool>& selected, int idx);
    void nextPlayer();
    void endGame();

    QString _p1, _p2;
    int     _pot;
    int     _currentPlayer;  // 0 or 1
    int     _scores[2];      // remaining tile sums
    bool    _roundDone[2];

    QVector<bool>     _tiles;     // tiles[0..8] correspond to 1..9; false=shut
    int               _roll;      // current dice total
    QVector<QCheckBox*> _tileBox; // one checkbox per tile
    QPushButton*      _rollBtn;
    QPushButton*      _confirmBtn;
    QLabel*           _statusLabel;
    QLabel*           _rollLabel;
    QLabel*           _scoreLabel;
    QLabel*           _logLabel;
};
