#pragma once

#include <QString>

enum class AttendanceStatus
{
    Present,
    Absent,
    Late,
    Excused
};

// Значение, которое хранится в БД
inline QString attendanceStatusToDb(AttendanceStatus status)
{
    switch (status) {
    case AttendanceStatus::Present: return "present";
    case AttendanceStatus::Absent:  return "absent";
    case AttendanceStatus::Late:    return "late";
    case AttendanceStatus::Excused: return "excused";
    }
    return "present";
}

inline bool attendanceStatusFromDb(const QString& text, AttendanceStatus& status)
{
    if (text == "present") { status = AttendanceStatus::Present; return true; }
    if (text == "absent")  { status = AttendanceStatus::Absent;  return true; }
    if (text == "late")    { status = AttendanceStatus::Late;    return true; }
    if (text == "excused") { status = AttendanceStatus::Excused; return true; }
    return false;
}

// Текст для интерфейса
inline QString attendanceStatusLabel(AttendanceStatus status)
{
    switch (status) {
    case AttendanceStatus::Present: return "Dalyvavo";
    case AttendanceStatus::Absent:  return "Nedalyvavo";
    case AttendanceStatus::Late:    return "Pavėlavo";
    case AttendanceStatus::Excused: return "Pateisinta priežastis";
    }
    return "";
}
