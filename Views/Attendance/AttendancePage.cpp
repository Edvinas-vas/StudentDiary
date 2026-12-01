#include "AttendancePage.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QComboBox>
#include <QDateEdit>
#include <QDate>
#include <QTextEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QDebug>

#include "Views/Common/StatCard.h"
#include "Views/Common/ClassSubjectSelector.h"

AttendancePage::AttendancePage(
    IAttendanceService& attendanceService,
    ICatalogService& catalogService,
    QWidget* parent
)
    : QWidget(parent),
      attendanceService(attendanceService),
      catalogService(catalogService)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    setupStudentPanel();
    setupTeacherPanel();

    mainLayout->addWidget(studentPanel);
    mainLayout->addWidget(teacherPanel);
}

void AttendancePage::setUser(const UserPtr& user)
{
    currentUser = user;

    const bool isStudent = user && user->isStudent();
    const bool isTeacher = user && user->isTeacher();

    studentPanel->setVisible(isStudent);
    teacherPanel->setVisible(isTeacher);

    if (isStudent)
        updateStudentAttendance();
    else if (isTeacher)
        selector->setTeacher(user->getProfileId());
}

// ---------------------------------------------------------------- ученик

void AttendancePage::setupStudentPanel()
{
    studentPanel = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(studentPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* title = new QLabel("Mano lankomumas");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel(
        "Pamokų lankymo statistika ir istorija. "
        "Pateisinti praleidimai į procentą neįskaičiuojami."
    );

    percentageCard = new StatCard("Lankomumas", studentPanel);
    totalCard = new StatCard("Iš viso pamokų", studentPanel);
    attendedCard = new StatCard("Lankytos pamokos", studentPanel);
    missedCard = new StatCard("Praleistos pamokos", studentPanel);

    QGridLayout* statsLayout = new QGridLayout();
    statsLayout->setSpacing(15);
    statsLayout->addWidget(percentageCard, 0, 0);
    statsLayout->addWidget(totalCard, 0, 1);
    statsLayout->addWidget(attendedCard, 1, 0);
    statsLayout->addWidget(missedCard, 1, 1);

    QLabel* historyTitle = new QLabel("Lankomumo istorija");
    historyTitle->setObjectName("sectionTitle");

    attendanceTable = new QTableWidget(studentPanel);
    attendanceTable->setColumnCount(5);
    attendanceTable->setHorizontalHeaderLabels({
        "Data",
        "Dalykas",
        "Dėstytojas",
        "Būsena",
        "Pastaba"
    });
    attendanceTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    attendanceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    attendanceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    attendanceTable->setAlternatingRowColors(true);

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(10);
    layout->addLayout(statsLayout);
    layout->addSpacing(15);
    layout->addWidget(historyTitle);
    layout->addWidget(attendanceTable);
}

void AttendancePage::updateStudentAttendance()
{
    QString error;

    AttendanceSummary summary;

    if (attendanceService.getSummary(currentUser->getProfileId(),
                                     summary, &error)) {
        percentageCard->setValue(
            QString::number(summary.attendancePercentage, 'f', 1) + "%");
        totalCard->setValue(QString::number(summary.totalLessons));
        attendedCard->setValue(QString::number(summary.attendedLessons));
        missedCard->setValue(QString::number(summary.missedLessons));
    }
    else {
        qDebug() << "Lankomumo suvestinės klaida:" << error;
    }

    QList<AttendanceRecord> records;

    if (!attendanceService.getStudentAttendance(currentUser->getProfileId(),
                                                records, &error)) {
        qDebug() << "Lankomumo istorijos klaida:" << error;
        return;
    }

    attendanceTable->setRowCount(records.size());

    for (int row = 0; row < records.size(); ++row) {
        const AttendanceRecord& record = records.at(row);

        attendanceTable->setItem(row, 0, new QTableWidgetItem(record.lessonDate));
        attendanceTable->setItem(row, 1, new QTableWidgetItem(record.subjectName));
        attendanceTable->setItem(row, 2, new QTableWidgetItem(record.teacherName));
        attendanceTable->setItem(row, 3, new QTableWidgetItem(
            attendanceStatusLabel(record.status)));
        attendanceTable->setItem(row, 4, new QTableWidgetItem(record.note));
    }

    attendanceTable->resizeRowsToContents();
}

// ---------------------------------------------------------------- учитель

void AttendancePage::setupTeacherPanel()
{
    teacherPanel = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(teacherPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* title = new QLabel("Pažymėti lankomumą");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel(
        "Pasirinkite klasę, mokinį ir dalyką, tada nurodykite lankomumą. "
        "Pakartotinis žymėjimas tai pačiai dienai atnaujina įrašą."
    );

    selector = new ClassSubjectSelector(catalogService, true, teacherPanel);

    QWidget* formWidget = new QWidget(teacherPanel);
    QFormLayout* form = new QFormLayout(formWidget);
    form->setContentsMargins(0, 0, 0, 0);

    dateEdit = new QDateEdit(QDate::currentDate());
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("dd.MM.yyyy");

    statusComboBox = new QComboBox();

    for (AttendanceStatus status : {
             AttendanceStatus::Present,
             AttendanceStatus::Absent,
             AttendanceStatus::Late,
             AttendanceStatus::Excused }) {
        statusComboBox->addItem(
            attendanceStatusLabel(status), static_cast<int>(status));
    }

    noteEdit = new QTextEdit();
    noteEdit->setPlaceholderText("Papildoma pastaba...");
    noteEdit->setMaximumHeight(80);

    form->addRow("Data:", dateEdit);
    form->addRow("Būsena:", statusComboBox);
    form->addRow("Pastaba:", noteEdit);

    saveButton = new QPushButton("Išsaugoti lankomumą");
    statusLabel = new QLabel();

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(15);
    layout->addWidget(selector);
    layout->addWidget(formWidget);
    layout->addWidget(saveButton);
    layout->addWidget(statusLabel);
    layout->addStretch();

    connect(selector, &ClassSubjectSelector::errorOccurred,
            statusLabel, &QLabel::setText);

    connect(saveButton, &QPushButton::clicked,
            this, &AttendancePage::saveAttendance);
}

void AttendancePage::saveAttendance()
{
    const int studentId = selector->studentId();
    const int subjectId = selector->subjectId();

    if (studentId <= 0 || subjectId <= 0) {
        QMessageBox::warning(this, "Klaida", "Pasirinkite mokinį ir dalyką.");
        return;
    }

    const auto status = static_cast<AttendanceStatus>(
        statusComboBox->currentData().toInt());

    QString error;

    const bool success = attendanceService.addAttendance(
        studentId,
        currentUser->getProfileId(),
        subjectId,
        dateEdit->date().toString("yyyy-MM-dd"),
        status,
        noteEdit->toPlainText().trimmed(),
        &error
    );

    if (!success) {
        QMessageBox::critical(this, "Išsaugojimo klaida", error);
        return;
    }

    statusLabel->setText("Lankomumas sėkmingai išsaugotas.");
    noteEdit->clear();

    QMessageBox::information(this, "Sėkmingai", "Mokinio lankomumas išsaugotas.");
}
