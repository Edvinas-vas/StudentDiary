#pragma once

#include <QWidget>
#include <QList>

#include "Models/User.h"
#include "Models/Records.h"
#include "Services/Interfaces/IScheduleService.h"

class QLabel;
class QTableWidget;

class TimetablePage : public QWidget
{
    Q_OBJECT

public:
    explicit TimetablePage(
        IScheduleService& scheduleService,
        QWidget* parent = nullptr
    );

    void setUser(const UserPtr& user);

private:
    void setupUI();
    void showLessons(const QList<LessonRecord>& lessons, bool showTeacherName);
    void clearTable();

    IScheduleService& scheduleService;

    QLabel* descriptionLabel = nullptr;
    QTableWidget* table = nullptr;
};
