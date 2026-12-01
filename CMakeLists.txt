cmake_minimum_required(VERSION 3.21)

project(StudentDiary LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS
        Core
        Widgets
        Sql
        Network
)

add_executable(StudentDiary
        main.cpp

        # База данных
        Database/DatabaseManager.cpp
        Database/DatabaseInitializer.cpp
        Database/DatabaseSeeder.cpp

        # Модели
        Models/User.cpp
        Models/UserFactory.cpp

        # Сервисы
        Services/PasswordHasher.cpp
        Services/AuthService.cpp
        Services/CatalogService.cpp
        Services/GradeService.cpp
        Services/HomeworkService.cpp
        Services/AttendanceService.cpp
        Services/ScheduleService.cpp

        # Представления
        Views/MainWindow.cpp
        Views/Login/LoginWindow.cpp
        Views/Common/StatCard.cpp
        Views/Common/ClassSubjectSelector.cpp
        Views/Dashboard/DashboardPage.cpp
        Views/Grades/GradesPage.cpp
        Views/Attendance/AttendancePage.cpp
        Views/Homework/HomeworkPage.cpp
        Views/Timetable/TimetablePage.cpp

        # Ресурсы
        Resources/resources.qrc
)

target_include_directories(StudentDiary PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(StudentDiary PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Sql
        Qt6::Network
)
