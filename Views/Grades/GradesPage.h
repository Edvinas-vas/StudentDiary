#pragma once

#include <QWidget>

#include "Models/User.h"
#include "Services/Interfaces/IGradeService.h"
#include "Services/Interfaces/ICatalogService.h"

class QTableWidget;
class QSpinBox;
class QTextEdit;
class QPushButton;
class QLabel;
class ClassSubjectSelector;

class GradesPage : public QWidget
{
    Q_OBJECT

public:
    GradesPage(
        IGradeService& gradeService,
        ICatalogService& catalogService,
        QWidget* parent = nullptr
    );

    void setUser(const UserPtr& user);

private:
    void setupStudentPanel();
    void setupTeacherPanel();

    void updateStudentGrades();
    void saveGrade();

    IGradeService& gradeService;
    ICatalogService& catalogService;
    UserPtr currentUser;

    // Панель ученика
    QWidget* studentPanel = nullptr;
    QTableWidget* gradesTable = nullptr;
    QTableWidget* subjectAveragesTable = nullptr;

    // Панель учителя
    QWidget* teacherPanel = nullptr;
    ClassSubjectSelector* selector = nullptr;
    QSpinBox* gradeSpinBox = nullptr;
    QTextEdit* gradeDescription = nullptr;
    QPushButton* saveGradeButton = nullptr;
    QLabel* gradeStatusLabel = nullptr;
};
