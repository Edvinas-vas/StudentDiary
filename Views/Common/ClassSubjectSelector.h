#pragma once

#include <QWidget>

#include "Services/Interfaces/ICatalogService.h"

class QComboBox;

// Выбор класса, (ученика) и предмета для учителя.
// Используется на страницах оценок, посещаемости и домашних заданий.
class ClassSubjectSelector : public QWidget
{
    Q_OBJECT

public:
    ClassSubjectSelector(
        ICatalogService& catalog,
        bool withStudents,
        QWidget* parent = nullptr
    );

    void setTeacher(int teacherId);

    int classId() const;
    int studentId() const;   // -1, если выбор ученика отключён
    int subjectId() const;

signals:
    void errorOccurred(const QString& message);

private:
    void loadStudents();
    void loadSubjects();

    ICatalogService& catalog;
    int teacherId = -1;

    QComboBox* classComboBox;
    QComboBox* studentComboBox;   // nullptr, если withStudents == false
    QComboBox* subjectComboBox;
};
