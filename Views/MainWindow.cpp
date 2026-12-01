#include "MainWindow.h"

#include "Login/LoginWindow.h"
#include "Dashboard/DashboardPage.h"
#include "Grades/GradesPage.h"
#include "Attendance/AttendancePage.h"
#include "Homework/HomeworkPage.h"
#include "Timetable/TimetablePage.h"

#include "Models/UserFactory.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QLayoutItem>
#include <QStyle>

MainWindow::MainWindow(const ServiceRegistry& services, QWidget* parent)
    : QMainWindow(parent),
      services(services),
      central(new QWidget(this)),
      sidebar(new QWidget(this)),
      contentArea(new QWidget(this)),
      sidebarLayout(new QVBoxLayout()),
      pages(new QStackedWidget(this)),
      loginWindow(new LoginWindow(*services.auth, central)),
      userNameLabel(new QLabel(this)),
      pageTitleLabel(new QLabel(this))
{
    setWindowTitle("Student Program");
    resize(1100, 700);
    setMinimumSize(900, 600);

    setupUI();

    connect(loginWindow, &LoginWindow::loginSuccessful,
            this, &MainWindow::configureForUser);

    connect(loginWindow, &LoginWindow::guestRequested,
            this, &MainWindow::handleGuest);

    showLogin();
}

QString MainWindow::pageTitle(PageId page)
{
    switch (page) {
    case PageId::Dashboard:  return "Pagrindinis";
    case PageId::Grades:     return "Pažymiai";
    case PageId::Attendance: return "Lankomumas";
    case PageId::Homework:   return "Namų darbai";
    case PageId::Timetable:  return "Tvarkaraštis";
    }
    return "";
}

void MainWindow::setupUI()
{
    setCentralWidget(central);

    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(230);

    sidebarLayout->setContentsMargins(20, 25, 20, 20);
    sidebarLayout->setSpacing(12);

    sidebar->setLayout(sidebarLayout);

    QVBoxLayout* contentLayout = new QVBoxLayout(contentArea);
    contentLayout->setContentsMargins(30, 25, 30, 25);
    contentLayout->setSpacing(20);

    QHBoxLayout* headerLayout = new QHBoxLayout();

    pageTitleLabel->setObjectName("pageTitle");
    userNameLabel->setObjectName("userNameLabel");

    headerLayout->addWidget(pageTitleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(userNameLabel);

    contentLayout->addLayout(headerLayout);
    contentLayout->addWidget(pages);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(contentArea, 1);

    setupSidebar();
    setupContent();
}

void MainWindow::setupSidebar()
{
    QLabel* logo = new QLabel("Student\nProgram", sidebar);
    logo->setObjectName("sidebarLogo");

    sidebarLayout->addWidget(logo);
    sidebarLayout->addSpacing(25);

    sidebarLayout->addStretch();

    QPushButton* logoutButton = new QPushButton("Atsijungti", sidebar);
    logoutButton->setObjectName("logoutButton");
    logoutButton->setCursor(Qt::PointingHandCursor);

    sidebarLayout->addWidget(logoutButton);

    connect(logoutButton, &QPushButton::clicked,
            this, &MainWindow::handleLogout);
}

void MainWindow::updateSidebar()
{
    // Удаляем старые кнопки меню
    for (int i = sidebarLayout->count() - 1; i >= 0; --i) {
        QLayoutItem* item = sidebarLayout->itemAt(i);
        QWidget* widget = item->widget();

        if (widget && widget->objectName() == "sidebarButton") {
            sidebarLayout->removeWidget(widget);
            delete widget;
        }
    }

    if (!currentUser)
        return;

    // Меню определяет сам пользователь (полиморфизм): сайдбар не знает о ролях
    int insertIndex = 2;

    for (PageId page : currentUser->availablePages()) {
        QPushButton* button = new QPushButton(pageTitle(page), sidebar);

        button->setObjectName("sidebarButton");
        button->setCursor(Qt::PointingHandCursor);
        button->setProperty("class", "sidebarButton");
        button->style()->unpolish(button);
        button->style()->polish(button);

        sidebarLayout->insertWidget(insertIndex, button);
        ++insertIndex;

        connect(button, &QPushButton::clicked, this,
                [this, page]() { showPage(page); });
    }
}

void MainWindow::addPage(PageId page, QWidget* widget)
{
    pages->addWidget(widget);
    pageMap.insert(page, widget);
}

void MainWindow::setupContent()
{
    dashboardPage = new DashboardPage(
        *services.grades, *services.attendance, *services.catalog);

    gradesPage = new GradesPage(*services.grades, *services.catalog);

    attendancePage = new AttendancePage(
        *services.attendance, *services.catalog);

    homeworkPage = new HomeworkPage(*services.homework, *services.catalog);

    timetablePage = new TimetablePage(*services.schedule);

    addPage(PageId::Dashboard,  dashboardPage);
    addPage(PageId::Grades,     gradesPage);
    addPage(PageId::Attendance, attendancePage);
    addPage(PageId::Homework,   homeworkPage);
    addPage(PageId::Timetable,  timetablePage);

    pages->setCurrentIndex(0);
}

void MainWindow::showPage(PageId page)
{
    QWidget* widget = pageMap.value(page, nullptr);

    if (!widget)
        return;

    pageTitleLabel->setText(pageTitle(page));
    pages->setCurrentWidget(widget);
}

void MainWindow::configureForUser(const UserPtr& user)
{
    if (!user)
        return;

    currentUser = user;

    updateSidebar();

    sidebar->show();
    contentArea->show();

    userNameLabel->setText(user->displayName());

    dashboardPage->setUser(user);
    gradesPage->setUser(user);
    attendancePage->setUser(user);
    homeworkPage->setUser(user);
    timetablePage->setUser(user);

    showPage(PageId::Dashboard);

    central->layout()->removeWidget(loginWindow);
    loginWindow->hide();
}

void MainWindow::showLogin()
{
    sidebar->hide();
    contentArea->hide();

    QHBoxLayout* layout = qobject_cast<QHBoxLayout*>(central->layout());

    layout->addWidget(loginWindow, 0, Qt::AlignCenter);
    loginWindow->clearFields();
    loginWindow->show();
}

void MainWindow::handleGuest()
{
    configureForUser(UserFactory::createGuest());
}

void MainWindow::handleLogout()
{
    currentUser.reset();
    updateSidebar();

    showLogin();
}
