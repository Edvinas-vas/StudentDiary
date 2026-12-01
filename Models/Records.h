#pragma once

#include <QString>

#include "Models/AttendanceStatus.h"

struct GradeRecord
{
    QString subjectName;
    int grade = 0;
    QString teacherName;
    QString description;
    QString createdAt;
};

struct SubjectAverage
{
    QString subjectName;
    double averageGrade = 0.0;
    int gradeCount = 0;
};

struct ClassRecord
{
    int id = 0;
    QString name;
};

struct StudentRecord
{
    int id = 0;
    QString firstName;
    QString lastName;

    QString fullName() const { return firstName + " " + lastName; }
};

struct SubjectRecord
{
    int id = 0;
    QString name;
};

struct AttendanceRecord
{
    QString subjectName;
    QString teacherName;
    QString lessonDate;
    AttendanceStatus status = AttendanceStatus::Present;
    QString note;
};

// Уважительные пропуски (excused) не входят в расчёт процента посещаемости
struct AttendanceSummary
{
    int totalLessons = 0;
    int attendedLessons = 0;   // present + late
    int missedLessons = 0;     // absent
    int excusedLessons = 0;    // excused
    double attendancePercentage = 0.0;
};

struct HomeworkRecord
{
    int id = 0;
    QString title;
    QString description;
    QString subjectName;
    QString teacherName;
    QString className;
    QString assignedAt;
    QString dueDate;
};

struct LessonRecord
{
    int id = 0;
    QString subjectName;
    QString teacherName;
    QString className;
    QString room;
    int dayOfWeek = 1;      // 1 = pirmadienis
    QString startTime;      // HH:mm
    QString endTime;        // HH:mm
};
