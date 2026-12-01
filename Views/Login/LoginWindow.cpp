#include "LoginWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QFrame>

LoginWindow::LoginWindow(
    IAuthService& authService,
    QWidget* parent
)
    : QWidget(parent),
      authService(authService),
      usernameInput(new QLineEdit(this)),
      passwordInput(new QLineEdit(this)),
      loginButton(new QPushButton("Prisijungti", this)),
      guestButton(new QPushButton("Tęsti kaip svečiui", this))
{
    setWindowTitle("Student Diary - Prisijungimas");
    setFixedSize(420, 480);
    setObjectName("loginWindow");

    // Antraštė
    QLabel* title = new QLabel("Student Program", this);
    title->setObjectName("loginTitle");
    title->setAlignment(Qt::AlignCenter);

    QLabel* subtitle = new QLabel(
        "Elektroninis mokyklos dienynas",
        this
    );
    subtitle->setObjectName("loginSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);

    // Prisijungimo vardo laukas
    QLabel* usernameLabel = new QLabel("Prisijungimo vardas", this);

    usernameInput->setPlaceholderText("Įveskite prisijungimo vardą");
    usernameInput->setObjectName("usernameInput");

    // Slaptažodžio laukas
    QLabel* passwordLabel = new QLabel("Slaptažodis", this);

    passwordInput->setPlaceholderText("Įveskite slaptažodį");
    passwordInput->setEchoMode(QLineEdit::Password);
    passwordInput->setObjectName("passwordInput");

    // Mygtukai
    loginButton->setObjectName("loginButton");
    guestButton->setObjectName("guestButton");

    loginButton->setCursor(Qt::PointingHandCursor);
    guestButton->setCursor(Qt::PointingHandCursor);

    // Skyriklis
    QFrame* separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setObjectName("loginSeparator");

    // Pagrindinis išdėstymas
    QVBoxLayout* layout = new QVBoxLayout(this);

    layout->setContentsMargins(40, 45, 40, 35);
    layout->setSpacing(12);

    layout->addWidget(title);
    layout->addWidget(subtitle);

    layout->addSpacing(25);

    layout->addWidget(usernameLabel);
    layout->addWidget(usernameInput);

    layout->addWidget(passwordLabel);
    layout->addWidget(passwordInput);

    layout->addSpacing(15);

    layout->addWidget(loginButton);

    layout->addSpacing(10);
    layout->addWidget(separator);
    layout->addSpacing(5);

    layout->addWidget(guestButton);

    // Paspaudimų apdorojimas
    connect(
        loginButton,
        &QPushButton::clicked,
        this,
        &LoginWindow::handleLogin
    );

    connect(
        guestButton,
        &QPushButton::clicked,
        this,
        &LoginWindow::guestRequested
    );

    // Enter klavišas taip pat paleidžia prisijungimą
    connect(
        passwordInput,
        &QLineEdit::returnPressed,
        this,
        &LoginWindow::handleLogin
    );
}

void LoginWindow::handleLogin()
{
    UserPtr user;
    QString errorMessage;

    const bool success = authService.login(
        usernameInput->text(),
        passwordInput->text(),
        user,
        &errorMessage
    );

    if (!success) {
        QMessageBox::warning(
            this,
            "Prisijungimo klaida",
            errorMessage
        );

        passwordInput->clear();
        passwordInput->setFocus();

        return;
    }

    emit loginSuccessful(user);
}

void LoginWindow::clearFields()
{
    usernameInput->clear();
    passwordInput->clear();
    usernameInput->setFocus();
}
