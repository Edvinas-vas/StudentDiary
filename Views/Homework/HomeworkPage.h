#pragma once

#include <QWidget>

#include "Models/User.h"
#include "Services/Interfaces/IHomeworkService.h"
#include "Services/Interfaces/ICatalogService.h"

class QTableWidget;
class QDateEdit;
class QTextEdit;
class QLineEdit;
class QPushButton;
class QLabel;
class ClassSubjectSelector;

class HomeworkPage : public QWidget
{
    Q_OBJECT

public:
    HomeworkPage(
        IHomeworkService& homeworkService,
        ICatalogService& catalogService,
        QWidget* parent = nullptr
    );

    void setUser(const UserPtr& user);

private:
    void setupStudentPanel();
    void setupTeacherPanel();

    void updateStudentHomework();
    void refreshTeacherHomework();
    void saveHomework();
    void deleteSelectedHomework();

    IHomeworkService& homeworkService;
    ICatalogService& catalogService;
    UserPtr currentUser;

    // Панель ученика
    QWidget* studentPanel = nullptr;
    QTableWidget* homeworkTable = nullptr;
    QLabel* studentStatusLabel = nullptr;

    // Панель учителя
    QWidget* teacherPanel = nullptr;
    ClassSubjectSelector* selector = nullptr;
    QLineEdit* titleEdit = nullptr;
    QTextEdit* descriptionEdit = nullptr;
    QDateEdit* dueDateEdit = nullptr;
    QPushButton* saveButton = nullptr;
    QLabel* teacherStatusLabel = nullptr;
    QTableWidget* teacherHomeworkTable = nullptr;
    QPushButton* deleteButton = nullptr;
};
