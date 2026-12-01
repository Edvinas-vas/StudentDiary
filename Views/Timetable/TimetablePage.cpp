#include "TimetablePage.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QStringList>
#include <QMap>
#include <QPair>
#include <QSizePolicy>
#include <algorithm>

namespace
{
    // Класс, расписание которого видит гость
    const QString GuestClassName = "PI25";

    const QStringList DayNames = {
        "Pirmadienis",
        "Antradienis",
        "Trečiadienis",
        "Ketvirtadienis",
        "Penktadienis",
        "Šeštadienis",
        "Sekmadienis"
    };
}

TimetablePage::TimetablePage(IScheduleService& scheduleService, QWidget* parent)
    : QWidget(parent),
      scheduleService(scheduleService)
{
    setupUI();
}

void TimetablePage::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);

    QLabel* titleLabel = new QLabel("Pamokų tvarkaraštis");
    titleLabel->setObjectName("sectionTitle");

    descriptionLabel = new QLabel();

    table = new QTableWidget(this);

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setMinimumHeight(55);

    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setAlternatingRowColors(true);
    table->setWordWrap(true);
    table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    layout->addWidget(titleLabel);
    layout->addWidget(descriptionLabel);
    layout->addWidget(table, 1);
}

void TimetablePage::setUser(const UserPtr& user)
{
    QList<LessonRecord> lessons;
    QString error;
    bool ok = false;
    bool showTeacherName = true;

    if (!user || user->isGuest()) {
        descriptionLabel->setText(GuestClassName + " klasės tvarkaraštis");
        ok = scheduleService.getClassScheduleByName(
            GuestClassName, lessons, &error);
    }
    else if (user->isStudent()) {
        descriptionLabel->setText("Jūsų klasės tvarkaraštis");
        ok = scheduleService.getStudentSchedule(
            user->getProfileId(), lessons, &error);
    }
    else {
        descriptionLabel->setText("Jūsų pamokų tvarkaraštis");
        showTeacherName = false;   // учителю показываем класс вместо учителя
        ok = scheduleService.getTeacherSchedule(
            user->getProfileId(), lessons, &error);
    }

    if (!ok) {
        descriptionLabel->setText("Klaida: " + error);
        clearTable();
        return;
    }

    showLessons(lessons, showTeacherName);
}

void TimetablePage::clearTable()
{
    table->clear();
    table->setRowCount(0);
    table->setColumnCount(0);
}

void TimetablePage::showLessons(
    const QList<LessonRecord>& lessons, bool showTeacherName)
{
    clearTable();

    if (lessons.isEmpty()) {
        descriptionLabel->setText(
            descriptionLabel->text() + " – pamokų nėra.");
        return;
    }

    // Уникальные временные слоты (начало, конец), отсортированные по времени
    QList<QPair<QString, QString>> timeSlots;

    for (const LessonRecord& lesson : lessons) {
        const QPair<QString, QString> timeSlot(lesson.startTime, lesson.endTime);

        if (!timeSlots.contains(timeSlot))
            timeSlots.append(timeSlot);
    }

    std::sort(timeSlots.begin(), timeSlots.end());

    int maxDay = 5;   // всегда показываем будни
    for (const LessonRecord& lesson : lessons)
        maxDay = std::max(maxDay, lesson.dayOfWeek);

    maxDay = std::min(maxDay, static_cast<int>(DayNames.size()));

    table->setRowCount(maxDay);
    table->setColumnCount(1 + timeSlots.size());

    QStringList headers = { "Diena" };

    for (const auto& timeSlot : timeSlots)
        headers << timeSlot.first + " - " + timeSlot.second;

    table->setHorizontalHeaderLabels(headers);

    for (int day = 0; day < maxDay; ++day)
        table->setItem(day, 0, new QTableWidgetItem(DayNames.at(day)));

    // Группируем занятия по ячейкам (день, слот)
    QMap<QPair<int, int>, QStringList> cells;

    for (const LessonRecord& lesson : lessons) {
        if (lesson.dayOfWeek < 1 || lesson.dayOfWeek > maxDay)
            continue;

        const int slotIdx = static_cast<int>(timeSlots.indexOf(
            QPair<QString, QString>(lesson.startTime, lesson.endTime)));

        QString text = lesson.subjectName;

        if (!lesson.room.isEmpty())
            text += "\nKab. " + lesson.room;

        text += "\n" + (showTeacherName ? lesson.teacherName
                                        : lesson.className);

        cells[{ lesson.dayOfWeek - 1, slotIdx }].append(text);
    }

    for (int day = 0; day < maxDay; ++day) {
        for (int col = 0; col < timeSlots.size(); ++col) {
            const QStringList texts = cells.value({ day, col });

            QTableWidgetItem* item = new QTableWidgetItem(
                texts.isEmpty() ? "-" : texts.join("\n\n"));

            item->setTextAlignment(Qt::AlignCenter);
            table->setItem(day, col + 1, item);
        }
    }
}
