#include "profilewidget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QTabWidget>
#include <QMessageBox>
#include <QTimer>

ProfileWidget::ProfileWidget(const QString& username, QWidget* parent)
    : QDialog(parent), _username(username)
{
    setWindowTitle("Profile — " + username);
    setMinimumWidth(380);

    auto* root = new QVBoxLayout(this);

    auto* tabs = new QTabWidget;

    // --- Stats tab ---
    auto* statsPage = new QWidget;
    auto* statsLayout = new QVBoxLayout(statsPage);

    Player* p = Database::instance().findPlayer(username);
    QString statsText;
    if (p) {
        statsText = QString(
            "<table width='100%' cellspacing='6'>"
            "<tr><td><b>Username:</b></td><td>%1</td></tr>"
            "<tr><td><b>Email:</b></td><td>%2</td></tr>"
            "<tr><td><b>Chips:</b></td><td>%3</td></tr>"
            "<tr><td colspan='2'><hr/></td></tr>"
            "<tr><td><b>Games Played:</b></td><td>%4</td></tr>"
            "<tr><td><b>Games Won:</b></td><td>%5</td></tr>"
            "<tr><td><b>Win Rate:</b></td><td>%6%</td></tr>"
            "<tr><td><b>Total Winnings:</b></td><td>%7 chips</td></tr>"
            "<tr><td><b>Total Losses:</b></td><td>%8 chips</td></tr>"
            "</table>"
        ).arg(p->username)
         .arg(p->email.isEmpty() ? "—" : p->email)
         .arg(p->chips)
         .arg(p->stats.gamesPlayed)
         .arg(p->stats.gamesWon)
         .arg(p->stats.gamesPlayed > 0
              ? QString::number(100.0 * p->stats.gamesWon / p->stats.gamesPlayed, 'f', 1)
              : "0.0")
         .arg(p->stats.totalWinnings)
         .arg(p->stats.totalLosses);
    } else {
        statsText = "Player not found.";
    }

    _statsLabel = new QLabel(statsText);
    _statsLabel->setTextFormat(Qt::RichText);
    _statsLabel->setWordWrap(true);
    statsLayout->addWidget(_statsLabel);
    statsLayout->addStretch();
    tabs->addTab(statsPage, "Stats");

    // --- Update info tab ---
    auto* infoPage   = new QWidget;
    auto* infoLayout = new QVBoxLayout(infoPage);

    auto* infoBox  = new QGroupBox("Update Email");
    auto* infoForm = new QFormLayout(infoBox);

    _emailEdit = new QLineEdit(p ? p->email : "");
    infoForm->addRow("Email:", _emailEdit);
    infoLayout->addWidget(infoBox);

    _emailStatus = new QLabel;
    _emailStatus->setAlignment(Qt::AlignCenter);
    infoLayout->addWidget(_emailStatus);

    auto* btnEmail = new QPushButton("Save Email");
    connect(btnEmail, &QPushButton::clicked, this, &ProfileWidget::doUpdateEmail);
    infoLayout->addWidget(btnEmail);
    infoLayout->addStretch();
    tabs->addTab(infoPage, "Update Info");

    // --- Change password tab ---
    auto* passPage   = new QWidget;
    auto* passLayout = new QVBoxLayout(passPage);

    auto* passBox  = new QGroupBox("Change Password");
    auto* passForm = new QFormLayout(passBox);

    _oldPass = new QLineEdit;
    _oldPass->setEchoMode(QLineEdit::Password);
    _oldPass->setPlaceholderText("Current password");
    passForm->addRow("Current:", _oldPass);

    _newPass = new QLineEdit;
    _newPass->setEchoMode(QLineEdit::Password);
    _newPass->setPlaceholderText("New password (min. 4 chars)");
    passForm->addRow("New:", _newPass);

    _newPass2 = new QLineEdit;
    _newPass2->setEchoMode(QLineEdit::Password);
    _newPass2->setPlaceholderText("Repeat new password");
    passForm->addRow("Confirm:", _newPass2);

    passLayout->addWidget(passBox);

    _passStatus = new QLabel;
    _passStatus->setAlignment(Qt::AlignCenter);
    passLayout->addWidget(_passStatus);

    auto* btnPass = new QPushButton("Change Password");
    connect(btnPass, &QPushButton::clicked, this, &ProfileWidget::doChangePassword);
    passLayout->addWidget(btnPass);
    passLayout->addStretch();
    tabs->addTab(passPage, "Password");

    root->addWidget(tabs);

    auto* btnClose = new QPushButton("Close");
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);
    root->addWidget(btnClose);
}

void ProfileWidget::doChangePassword() {
    _passStatus->clear();
    QString oldP = _oldPass->text();
    QString newP = _newPass->text();
    QString newP2= _newPass2->text();

    if (oldP.isEmpty() || newP.isEmpty()) {
        _passStatus->setStyleSheet("color: #ff6666;");
        _passStatus->setText("Please fill in all fields.");
        return;
    }
    if (newP != newP2) {
        _passStatus->setStyleSheet("color: #ff6666;");
        _passStatus->setText("New passwords do not match.");
        return;
    }
    if (!Database::instance().changePassword(_username, oldP, newP)) {
        _passStatus->setStyleSheet("color: #ff6666;");
        _passStatus->setText("Current password is incorrect, or new password too short.");
        return;
    }
    _oldPass->clear(); _newPass->clear(); _newPass2->clear();
    _passStatus->setStyleSheet("color: #66cc66;");
    _passStatus->setText("Password changed successfully!");
}

void ProfileWidget::doUpdateEmail() {
    _emailStatus->clear();
    if (!Database::instance().updateEmail(_username, _emailEdit->text())) {
        _emailStatus->setStyleSheet("color: #ff6666;");
        _emailStatus->setText("Failed to update email.");
        return;
    }
    _emailStatus->setStyleSheet("color: #66cc66;");
    _emailStatus->setText("Email updated!");
}
