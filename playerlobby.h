#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QComboBox>
#include <QSpinBox>

// Shown after a player logs in. Lets them manage their account or issue/accept
// a game challenge to the player on the opposite panel.
class PlayerLobby : public QWidget {
    Q_OBJECT
public:
    explicit PlayerLobby(int playerNumber, QWidget* parent = nullptr);

    void setUsername(const QString& username);
    QString username() const { return _username; }

    // Called by MainWindow to show an incoming challenge
    void showChallenge(const QString& fromUser, const QString& game, int bet);
    void clearChallenge();

signals:
    void loggedOut();
    void challengeIssued(const QString& game, int bet);
    void challengeAccepted();
    void challengeDeclined();
    void profileRequested();

private slots:
    void doLogout();
    void doIssueChallenge();
    void doAccept();
    void doDecline();
    void doProfile();
    void doDeposit();
    void updateChipsDisplay();

private:
    int          _playerNum;
    QString      _username;

    QLabel*      _nameLabel;
    QLabel*      _chipsLabel;
    QGroupBox*   _challengeBox;
    QLabel*      _challengeLabel;
    QPushButton* _acceptBtn;
    QPushButton* _declineBtn;
    QComboBox*   _gameCombo;
    QSpinBox*    _betSpin;
    QPushButton* _challengeBtn;
};
