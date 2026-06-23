#pragma once
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStackedWidget>

// Shown in each player panel before login. Handles login, registration, and
// the secret admin login (username ADMIN).
class LoginWidget : public QWidget {
    Q_OBJECT
public:
    explicit LoginWidget(int playerNumber, QWidget* parent = nullptr);

    // Called by MainWindow when the account is already active on the other panel
    void showError(const QString& msg);

signals:
    void loggedIn(const QString& username);
    void adminLoggedIn();

private slots:
    void doLogin();
    void doRegister();
    void showRegisterForm();
    void showLoginForm();

private:
    void buildLoginPage();
    void buildRegisterPage();

    int          _playerNum;
    QStackedWidget* _stack;

    // Login page widgets
    QLineEdit*   _loginUser;
    QLineEdit*   _loginPass;
    QLabel*      _loginStatus;

    // Register page widgets
    QLineEdit*   _regUser;
    QLineEdit*   _regPass;
    QLineEdit*   _regPass2;
    QLineEdit*   _regEmail;
    QLabel*      _regStatus;
};
