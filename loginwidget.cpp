#include "loginwidget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QTimer>

LoginWidget::LoginWidget(int playerNumber, QWidget* parent)
    : QWidget(parent), _playerNum(playerNumber)
{
    _stack = new QStackedWidget(this);
    buildLoginPage();
    buildRegisterPage();

    auto* root = new QVBoxLayout(this);
    root->addWidget(_stack);
}

void LoginWidget::buildLoginPage() {
    auto* page   = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setSpacing(12);

    auto* title = new QLabel(QString("~~ Player %1 ~~").arg(_playerNum));
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #cfc2a0;");
    layout->addWidget(title);

    auto* sub = new QLabel("Ancient Casino");
    sub->setAlignment(Qt::AlignCenter);
    sub->setStyleSheet("font-size: 13px; color: #8a8070;");
    layout->addWidget(sub);

    layout->addSpacing(20);

    auto* box  = new QGroupBox("Sign In");
    auto* form = new QFormLayout(box);

    _loginUser = new QLineEdit;
    _loginUser->setPlaceholderText("Username");
    form->addRow("Username:", _loginUser);

    _loginPass = new QLineEdit;
    _loginPass->setPlaceholderText("Password");
    _loginPass->setEchoMode(QLineEdit::Password);
    form->addRow("Password:", _loginPass);

    layout->addWidget(box);

    _loginStatus = new QLabel;
    _loginStatus->setAlignment(Qt::AlignCenter);
    _loginStatus->setStyleSheet("color: #ff6666;");
    layout->addWidget(_loginStatus);

    auto* btnLogin = new QPushButton("Enter the Casino");
    connect(btnLogin, &QPushButton::clicked, this, &LoginWidget::doLogin);
    connect(_loginPass, &QLineEdit::returnPressed, this, &LoginWidget::doLogin);
    layout->addWidget(btnLogin);

    auto* btnReg = new QPushButton("Create Account");
    btnReg->setStyleSheet("background-color: #1c1a17; border: 1px solid #5a5040;");
    connect(btnReg, &QPushButton::clicked, this, &LoginWidget::showRegisterForm);
    layout->addWidget(btnReg);

    auto* hint = new QLabel("(Admin: username ADMIN)");
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet("color: #5a5848; font-size: 11px;");
    layout->addWidget(hint);

    layout->addStretch();
    _stack->addWidget(page);  // index 0
}

void LoginWidget::buildRegisterPage() {
    auto* page   = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setSpacing(10);

    auto* title = new QLabel("Create New Account");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #cfc2a0;");
    layout->addWidget(title);

    auto* sub = new QLabel("New players start with 1,000 chips");
    sub->setAlignment(Qt::AlignCenter);
    sub->setStyleSheet("color: #8a8070; font-size: 11px;");
    layout->addWidget(sub);

    layout->addSpacing(10);

    auto* box  = new QGroupBox("Registration");
    auto* form = new QFormLayout(box);

    _regUser = new QLineEdit;
    _regUser->setPlaceholderText("Choose a username");
    form->addRow("Username:", _regUser);

    _regEmail = new QLineEdit;
    _regEmail->setPlaceholderText("your@email.com (optional)");
    form->addRow("Email:", _regEmail);

    _regPass = new QLineEdit;
    _regPass->setPlaceholderText("Min. 4 characters");
    _regPass->setEchoMode(QLineEdit::Password);
    form->addRow("Password:", _regPass);

    _regPass2 = new QLineEdit;
    _regPass2->setPlaceholderText("Repeat password");
    _regPass2->setEchoMode(QLineEdit::Password);
    form->addRow("Confirm:", _regPass2);

    layout->addWidget(box);

    _regStatus = new QLabel;
    _regStatus->setAlignment(Qt::AlignCenter);
    _regStatus->setStyleSheet("color: #ff6666;");
    layout->addWidget(_regStatus);

    auto* btnReg = new QPushButton("Register");
    connect(btnReg, &QPushButton::clicked, this, &LoginWidget::doRegister);
    layout->addWidget(btnReg);

    auto* btnBack = new QPushButton("Back to Login");
    btnBack->setStyleSheet("background-color: #1c1a17; border: 1px solid #5a5040;");
    connect(btnBack, &QPushButton::clicked, this, &LoginWidget::showLoginForm);
    layout->addWidget(btnBack);

    layout->addStretch();
    _stack->addWidget(page);  // index 1
}

void LoginWidget::showLoginForm()   { _stack->setCurrentIndex(0); _loginStatus->clear(); }
void LoginWidget::showRegisterForm(){ _stack->setCurrentIndex(1); _regStatus->clear(); }

void LoginWidget::showError(const QString& msg) {
    _stack->setCurrentIndex(0);
    _loginStatus->setStyleSheet("color: #ff6666;");
    _loginStatus->setText(msg);
}

void LoginWidget::doLogin() {
    QString user = _loginUser->text().trimmed();
    QString pass = _loginPass->text();
    _loginStatus->clear();

    if (user.isEmpty() || pass.isEmpty()) {
        _loginStatus->setText("Please fill in all fields.");
        return;
    }

    // Secret admin path
    if (user.toUpper() == "ADMIN") {
        if (Database::instance().authenticate(user, pass)) {
            _loginPass->clear();
            emit adminLoggedIn();
            return;
        }
        _loginStatus->setText("Invalid admin credentials.");
        return;
    }

    if (!Database::instance().authenticate(user, pass)) {
        _loginStatus->setText("Invalid username or password.");
        return;
    }

    _loginPass->clear();
    emit loggedIn(user);
}

void LoginWidget::doRegister() {
    QString user  = _regUser->text().trimmed();
    QString email = _regEmail->text().trimmed();
    QString pass  = _regPass->text();
    QString pass2 = _regPass2->text();
    _regStatus->setStyleSheet("color: #ff6666;");
    _regStatus->clear();

    if (user.isEmpty() || pass.isEmpty()) {
        _regStatus->setText("Username and password are required.");
        return;
    }
    if (pass.length() < 4) {
        _regStatus->setText("Password must be at least 4 characters.");
        return;
    }
    if (pass != pass2) {
        _regStatus->setText("Passwords do not match.");
        return;
    }
    if (user.toUpper() == "ADMIN") {
        _regStatus->setText("That username is reserved.");
        return;
    }

    if (!Database::instance().registerPlayer(user, pass, email)) {
        _regStatus->setText("Username already taken.");
        return;
    }

    _regStatus->setStyleSheet("color: #66cc66;");
    _regStatus->setText("Account created! You may now log in.");

    _regUser->clear(); _regPass->clear(); _regPass2->clear(); _regEmail->clear();
    QTimer::singleShot(1500, this, &LoginWidget::showLoginForm);
}
