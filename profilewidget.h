#pragma once
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

// Dialog for viewing stats, changing email, and changing password.
class ProfileWidget : public QDialog {
    Q_OBJECT
public:
    explicit ProfileWidget(const QString& username, QWidget* parent = nullptr);

private slots:
    void doChangePassword();
    void doUpdateEmail();

private:
    QString    _username;
    QLabel*    _statsLabel;
    QLineEdit* _emailEdit;
    QLineEdit* _oldPass;
    QLineEdit* _newPass;
    QLineEdit* _newPass2;
    QLabel*    _passStatus;
    QLabel*    _emailStatus;
};
