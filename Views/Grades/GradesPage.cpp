#include "GradesPage.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QAbstractSpinBox>
#include <QSpinBox>
#include <QTextEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QDebug>

#include "Views/Common/ClassSubjectSelector.h"

GradesPage::GradesPage(
    IGradeService& gradeService,
    ICatalogService& catalogService,
    QWidget* parent
)
    : QWidget(parent),
      gradeService(gradeService),
      catalogService(catalogService)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    setupStudentPanel();
    setupTeacherPanel();

    mainLayout->addWidget(studentPanel);
    mainLayout->addWidget(teacherPanel);
}

void GradesPage::setUser(const UserPtr& user)
{
    currentUser = user;

    const bool isStudent = user && user->isStudent();
    const bool isTeacher = user && user->isTeacher();

    studentPanel->setVisible(isStudent);
    teacherPanel->setVisible(isTeacher);

    if (isStudent)
        updateStudentGrades();
    else if (isTeacher)
        selector->setTeacher(user->getProfileId());
}

// ---------------------------------------------------------------- ученик

void GradesPage::setupStudentPanel()
{
    studentPanel = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(studentPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* averagesTitle = new QLabel("Dalykų pažymių vidurkiai");
    averagesTitle->setObjectName("sectionTitle");

    subjectAveragesTable = new QTableWidget(studentPanel);
    subjectAveragesTable->setColumnCount(3);
    subjectAveragesTable->setHorizontalHeaderLabels({
        "Dalykas",
        "Pažymių vidurkis",
        "Pažymių skaičius"
    });
    subjectAveragesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    subjectAveragesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    subjectAveragesTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    QLabel* gradesTitle = new QLabel("Pažymių istorija");
    gradesTitle->setObjectName("sectionTitle");

    gradesTable = new QTableWidget(studentPanel);
    gradesTable->setColumnCount(5);
    gradesTable->setHorizontalHeaderLabels({
        "Dalykas",
        "Pažymys",
        "Mokytojas",
        "Aprašymas",
        "Data"
    });
    gradesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    gradesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    gradesTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    layout->addWidget(averagesTitle);
    layout->addWidget(subjectAveragesTable);
    layout->addSpacing(15);
    layout->addWidget(gradesTitle);
    layout->addWidget(gradesTable);
}

void GradesPage::updateStudentGrades()
{
    gradesTable->setRowCount(0);
    subjectAveragesTable->setRowCount(0);

    QString error;
    QList<GradeRecord> grades;

    if (!gradeService.getStudentGrades(currentUser->getProfileId(),
                                       grades, &error)) {
        qDebug() << "Nepavyko įkelti pažymių:" << error;
        return;
    }

    gradesTable->setRowCount(grades.size());

    for (int row = 0; row < grades.size(); ++row) {
        const GradeRecord& grade = grades.at(row);

        gradesTable->setItem(row, 0, new QTableWidgetItem(grade.subjectName));
        gradesTable->setItem(row, 1, new QTableWidgetItem(QString::number(grade.grade)));
        gradesTable->setItem(row, 2, new QTableWidgetItem(grade.teacherName));
        gradesTable->setItem(row, 3, new QTableWidgetItem(grade.description));
        gradesTable->setItem(row, 4, new QTableWidgetItem(grade.createdAt));
    }

    QList<SubjectAverage> averages;

    if (!gradeService.getSubjectAverages(currentUser->getProfileId(),
                                         averages, &error)) {
        qDebug() << "Nepavyko įkelti dalykų pažymių vidurkių" << error;
        return;
    }

    subjectAveragesTable->setRowCount(averages.size());

    for (int row = 0; row < averages.size(); ++row) {
        const SubjectAverage& average = averages.at(row);

        subjectAveragesTable->setItem(row, 0, new QTableWidgetItem(average.subjectName));
        subjectAveragesTable->setItem(row, 1, new QTableWidgetItem(
            QString::number(average.averageGrade, 'f', 2)));
        subjectAveragesTable->setItem(row, 2, new QTableWidgetItem(
            QString::number(average.gradeCount)));
    }
}

// ---------------------------------------------------------------- учитель

void GradesPage::setupTeacherPanel()
{
    teacherPanel = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(teacherPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* title = new QLabel("Pažymio įrašymas");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel(
        "Pasirinkite klasę, mokinį ir dalyką, tada įrašykite pažymį."
    );

    selector = new ClassSubjectSelector(catalogService, true, teacherPanel);

    QWidget* formWidget = new QWidget(teacherPanel);
    QFormLayout* form = new QFormLayout(formWidget);
    form->setContentsMargins(0, 0, 0, 0);

    gradeSpinBox = new QSpinBox(formWidget);
    gradeSpinBox->setRange(1, 10);
    gradeSpinBox->setValue(10);
    gradeSpinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);

    gradeDescription = new QTextEdit(formWidget);
    gradeDescription->setPlaceholderText("Pavyzdžiui: Kontrolinis darbas");
    gradeDescription->setMaximumHeight(90);

    form->addRow("Pažymys:", gradeSpinBox);
    form->addRow("Aprašymas:", gradeDescription);

    saveGradeButton = new QPushButton("Įrašyti pažymį", teacherPanel);
    gradeStatusLabel = new QLabel(teacherPanel);

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addWidget(selector);
    layout->addWidget(formWidget);
    layout->addWidget(saveGradeButton);
    layout->addWidget(gradeStatusLabel);
    layout->addStretch();

    connect(selector, &ClassSubjectSelector::errorOccurred,
            gradeStatusLabel, &QLabel::setText);

    connect(saveGradeButton, &QPushButton::clicked,
            this, &GradesPage::saveGrade);
}

void GradesPage::saveGrade()
{
    const int studentId = selector->studentId();
    const int subjectId = selector->subjectId();

    if (studentId <= 0 || subjectId <= 0) {
        QMessageBox::warning(this, "Klaida", "Pasirinkite mokinį ir dalyką.");
        return;
    }

    QString error;

    const bool success = gradeService.addGrade(
        studentId,
        currentUser->getProfileId(),
        subjectId,
        gradeSpinBox->value(),
        gradeDescription->toPlainText().trimmed(),
        &error
    );

    if (!success) {
        QMessageBox::critical(this, "Išsaugojimo klaida", error);
        return;
    }

    gradeStatusLabel->setText("Pažymys sėkmingai išsaugotas!");
    gradeDescription->clear();

    QMessageBox::information(this, "Sėkmingai", "Pažymys įrašytas mokiniui.");
}
