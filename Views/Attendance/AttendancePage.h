#pragma once

#include <QWidget>

#include "Models/User.h"
#include "Services/Interfaces/IAttendanceService.h"
#include "Services/Interfaces/ICatalogService.h"

class QTableWidget;
class QComboBox;
class QDateEdit;
class QTextEdit;
class QPushButton;
class QLabel;
class StatCard;
class ClassSubjectSelector;

class AttendancePage : public QWidget
{
    Q_OBJECT

public:
    AttendancePage(
        IAttendanceService& attendanceService,
        ICatalogService& catalogService,
        QWidget* parent = nullptr
    );

    void setUser(const UserPtr& user);

private:
    void setupStudentPanel();
    void setupTeacherPanel();

    void updateStudentAttendance();
    void saveAttendance();

    IAttendanceService& attendanceService;
    ICatalogService& catalogService;
    UserPtr currentUser;

    // Панель ученика
    QWidget* studentPanel = nullptr;
    StatCard* percentageCard = nullptr;
    StatCard* totalCard = nullptr;
    StatCard* attendedCard = nullptr;
    StatCard* missedCard = nullptr;
    QTableWidget* attendanceTable = nullptr;

    // Панель учителя
    QWidget* teacherPanel = nullptr;
    ClassSubjectSelector* selector = nullptr;
    QDateEdit* dateEdit = nullptr;
    QComboBox* statusComboBox = nullptr;
    QTextEdit* noteEdit = nullptr;
    QPushButton* saveButton = nullptr;
    QLabel* statusLabel = nullptr;
};
