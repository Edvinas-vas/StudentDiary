#pragma once

#include <QMainWindow>
#include <QMap>
#include <QString>

#include "Models/User.h"
#include "Models/PageId.h"
#include "Services/ServiceRegistry.h"

class QWidget;
class QVBoxLayout;
class QStackedWidget;
class QLabel;
class LoginWindow;

class DashboardPage;
class GradesPage;
class AttendancePage;
class HomeworkPage;
class TimetablePage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(
        const ServiceRegistry& services,
        QWidget* parent = nullptr
    );

private slots:
    void configureForUser(const UserPtr& user);
    void handleGuest();
    void handleLogout();

private:
    void setupUI();
    void setupSidebar();
    void updateSidebar();
    void setupContent();

    void showLogin();
    void showPage(PageId page);
    void addPage(PageId page, QWidget* widget);

    static QString pageTitle(PageId page);

    ServiceRegistry services;
    UserPtr currentUser;

    QWidget* central;
    QWidget* sidebar;
    QWidget* contentArea;
    QVBoxLayout* sidebarLayout;
    QStackedWidget* pages;
    LoginWindow* loginWindow;
    QLabel* userNameLabel;
    QLabel* pageTitleLabel;

    QMap<PageId, QWidget*> pageMap;

    DashboardPage* dashboardPage = nullptr;
    GradesPage* gradesPage = nullptr;
    AttendancePage* attendancePage = nullptr;
    HomeworkPage* homeworkPage = nullptr;
    TimetablePage* timetablePage = nullptr;
};
