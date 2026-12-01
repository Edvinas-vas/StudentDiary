#pragma once

#include <QWidget>

#include "Models/User.h"
#include "Services/Interfaces/IAuthService.h"

class QLineEdit;
class QPushButton;

class LoginWindow : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWindow(
        IAuthService& authService,
        QWidget* parent = nullptr
    );

    void clearFields();

signals:
    void loginSuccessful(const UserPtr& user);
    void guestRequested();

private:
    void handleLogin();

    IAuthService& authService;

    QLineEdit* usernameInput;
    QLineEdit* passwordInput;

    QPushButton* loginButton;
    QPushButton* guestButton;
};
