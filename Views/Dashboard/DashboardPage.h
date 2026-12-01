#pragma once

#include <QWidget>

#include "Models/User.h"
#include "Services/Interfaces/IGradeService.h"
#include "Services/Interfaces/IAttendanceService.h"
#include "Services/Interfaces/ICatalogService.h"

class QLabel;
class StatCard;

class DashboardPage : public QWidget
{
    Q_OBJECT

public:
    DashboardPage(
        IGradeService& gradeService,
        IAttendanceService& attendanceService,
        ICatalogService& catalogService,
        QWidget* parent = nullptr
    );

    void setUser(const UserPtr& user);

private:
    void setupUI();
    void showEmpty(const QString& caption);
    void showStudent(const User& user);

    IGradeService& gradeService;
    IAttendanceService& attendanceService;
    ICatalogService& catalogService;

    StatCard* averageGradeCard = nullptr;
    StatCard* gradeCountCard = nullptr;
    StatCard* attendanceCard = nullptr;
    StatCard* missedLessonsCard = nullptr;
    QLabel* classNameLabel = nullptr;
};
