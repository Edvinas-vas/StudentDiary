#pragma once

#include <QString>

enum class Role
{
    Guest,
    Student,
    Teacher
};

inline QString roleToString(Role role)
{
    switch (role) {
    case Role::Student: return "student";
    case Role::Teacher: return "teacher";
    case Role::Guest:   return "guest";
    }
    return "guest";
}

// Возвращает false, если строка не соответствует известной роли
inline bool roleFromString(const QString& text, Role& role)
{
    if (text == "student") { role = Role::Student; return true; }
    if (text == "teacher") { role = Role::Teacher; return true; }
    if (text == "guest")   { role = Role::Guest;   return true; }
    return false;
}
