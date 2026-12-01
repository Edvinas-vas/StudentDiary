#include "HomeworkPage.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QDateEdit>
#include <QDate>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QColor>

#include "Views/Common/ClassSubjectSelector.h"

HomeworkPage::HomeworkPage(
    IHomeworkService& homeworkService,
    ICatalogService& catalogService,
    QWidget* parent
)
    : QWidget(parent),
      homeworkService(homeworkService),
      catalogService(catalogService)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    setupStudentPanel();
    setupTeacherPanel();

    mainLayout->addWidget(studentPanel);
    mainLayout->addWidget(teacherPanel);
}

void HomeworkPage::setUser(const UserPtr& user)
{
    currentUser = user;

    const bool isStudent = user && user->isStudent();
    const bool isTeacher = user && user->isTeacher();

    studentPanel->setVisible(isStudent);
    teacherPanel->setVisible(isTeacher);

    if (isStudent) {
        updateStudentHomework();
    }
    else if (isTeacher) {
        selector->setTeacher(user->getProfileId());
        refreshTeacherHomework();
    }
}

// ---------------------------------------------------------------- ученик

void HomeworkPage::setupStudentPanel()
{
    studentPanel = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(studentPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* title = new QLabel("Namų darbai");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel("Dėstytojų paskirtų namų darbų sąrašas.");

    homeworkTable = new QTableWidget(studentPanel);
    homeworkTable->setColumnCount(5);
    homeworkTable->setHorizontalHeaderLabels({
        "Dalykas",
        "Užduotis",
        "Dėstytojas",
        "Paskyrimo data",
        "Atsiskaitymo terminas"
    });
    homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    homeworkTable->setAlternatingRowColors(true);

    studentStatusLabel = new QLabel();

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(10);
    layout->addWidget(homeworkTable);
    layout->addWidget(studentStatusLabel);
}

void HomeworkPage::updateStudentHomework()
{
    QList<HomeworkRecord> homework;
    QString error;

    if (!homeworkService.getStudentHomework(currentUser->getProfileId(),
                                            homework, &error)) {
        studentStatusLabel->setText("Įkėlimo klaida: " + error);
        return;
    }

    homeworkTable->setRowCount(0);

    for (const HomeworkRecord& record : homework) {
        const int row = homeworkTable->rowCount();
        homeworkTable->insertRow(row);

        homeworkTable->setItem(row, 0, new QTableWidgetItem(record.subjectName));
        homeworkTable->setItem(row, 1, new QTableWidgetItem(record.title));
        homeworkTable->setItem(row, 2, new QTableWidgetItem(record.teacherName));
        homeworkTable->setItem(row, 3, new QTableWidgetItem(record.assignedAt));
        homeworkTable->setItem(row, 4, new QTableWidgetItem(record.dueDate));

        // Выделяем просроченные задания
        const QDate dueDate = QDate::fromString(
            record.dueDate.left(10), "yyyy-MM-dd");

        if (dueDate.isValid() && dueDate < QDate::currentDate()) {
            for (int column = 0; column < homeworkTable->columnCount(); ++column)
                homeworkTable->item(row, column)->setForeground(QColor("#e05252"));
        }
    }

    studentStatusLabel->setText(
        QString("Iš viso užduočių: %1").arg(homework.size()));

    homeworkTable->resizeRowsToContents();
}

// ---------------------------------------------------------------- учитель

void HomeworkPage::setupTeacherPanel()
{
    teacherPanel = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(teacherPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* title = new QLabel("Namų darbų valdymas");
    title->setObjectName("sectionTitle");

    QLabel* description = new QLabel(
        "Kurkite užduotis ir skirkite jas pasirinktoms klasėms."
    );

    selector = new ClassSubjectSelector(catalogService, false, teacherPanel);

    QWidget* formWidget = new QWidget(teacherPanel);
    QFormLayout* form = new QFormLayout(formWidget);
    form->setContentsMargins(0, 0, 0, 0);

    titleEdit = new QLineEdit();
    titleEdit->setPlaceholderText("Užduoties pavadinimas");

    descriptionEdit = new QTextEdit();
    descriptionEdit->setPlaceholderText("Užduoties aprašymas...");
    descriptionEdit->setMaximumHeight(90);

    dueDateEdit = new QDateEdit(QDate::currentDate());
    dueDateEdit->setCalendarPopup(true);
    dueDateEdit->setDisplayFormat("dd.MM.yyyy");

    form->addRow("Pavadinimas:", titleEdit);
    form->addRow("Aprašymas:", descriptionEdit);
    form->addRow("Atsiskaitymo terminas:", dueDateEdit);

    saveButton = new QPushButton("Sukurti užduotį");
    teacherStatusLabel = new QLabel();

    QLabel* listTitle = new QLabel("Mano paskirti namų darbai");
    listTitle->setObjectName("sectionTitle");

    teacherHomeworkTable = new QTableWidget(teacherPanel);
    teacherHomeworkTable->setColumnCount(5);
    teacherHomeworkTable->setHorizontalHeaderLabels({
        "Klasė",
        "Dalykas",
        "Užduotis",
        "Paskyrimo data",
        "Atsiskaitymo terminas"
    });
    teacherHomeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    teacherHomeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    teacherHomeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    teacherHomeworkTable->setSelectionMode(QAbstractItemView::SingleSelection);
    teacherHomeworkTable->setAlternatingRowColors(true);

    deleteButton = new QPushButton("Ištrinti pasirinktą užduotį");

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(10);
    layout->addWidget(selector);
    layout->addWidget(formWidget);
    layout->addWidget(saveButton);
    layout->addWidget(teacherStatusLabel);
    layout->addSpacing(10);
    layout->addWidget(listTitle);
    layout->addWidget(teacherHomeworkTable, 1);
    layout->addWidget(deleteButton);

    connect(selector, &ClassSubjectSelector::errorOccurred,
            teacherStatusLabel, &QLabel::setText);

    connect(saveButton, &QPushButton::clicked,
            this, &HomeworkPage::saveHomework);

    connect(deleteButton, &QPushButton::clicked,
            this, &HomeworkPage::deleteSelectedHomework);
}

void HomeworkPage::refreshTeacherHomework()
{
    QList<HomeworkRecord> homework;
    QString error;

    teacherHomeworkTable->setRowCount(0);

    if (!homeworkService.getTeacherHomework(currentUser->getProfileId(),
                                            homework, &error)) {
        teacherStatusLabel->setText("Įkėlimo klaida: " + error);
        return;
    }

    teacherHomeworkTable->setRowCount(homework.size());

    for (int row = 0; row < homework.size(); ++row) {
        const HomeworkRecord& record = homework.at(row);

        QTableWidgetItem* classItem = new QTableWidgetItem(record.className);
        classItem->setData(Qt::UserRole, record.id);   // id для удаления

        teacherHomeworkTable->setItem(row, 0, classItem);
        teacherHomeworkTable->setItem(row, 1, new QTableWidgetItem(record.subjectName));
        teacherHomeworkTable->setItem(row, 2, new QTableWidgetItem(record.title));
        teacherHomeworkTable->setItem(row, 3, new QTableWidgetItem(record.assignedAt));
        teacherHomeworkTable->setItem(row, 4, new QTableWidgetItem(record.dueDate));
    }

    teacherHomeworkTable->resizeRowsToContents();
}

void HomeworkPage::saveHomework()
{
    const int classId = selector->classId();
    const int subjectId = selector->subjectId();

    if (classId <= 0 || subjectId <= 0) {
        QMessageBox::warning(this, "Klaida", "Pasirinkite klasę ir dalyką.");
        return;
    }

    QString error;

    const bool success = homeworkService.addHomework(
        currentUser->getProfileId(),
        subjectId,
        classId,
        titleEdit->text().trimmed(),
        descriptionEdit->toPlainText().trimmed(),
        dueDateEdit->date().toString("yyyy-MM-dd"),
        &error
    );

    if (!success) {
        QMessageBox::critical(this, "Išsaugojimo klaida", error);
        return;
    }

    titleEdit->clear();
    descriptionEdit->clear();

    teacherStatusLabel->setText("Namų darbas sėkmingai sukurtas.");
    refreshTeacherHomework();

    QMessageBox::information(this, "Sėkmingai",
                             "Namų darbas išsaugotas duomenų bazėje.");
}

void HomeworkPage::deleteSelectedHomework()
{
    const int row = teacherHomeworkTable->currentRow();

    if (row < 0) {
        QMessageBox::warning(this, "Klaida", "Pasirinkite užduotį iš sąrašo.");
        return;
    }

    const int homeworkId =
        teacherHomeworkTable->item(row, 0)->data(Qt::UserRole).toInt();

    const auto answer = QMessageBox::question(
        this,
        "Patvirtinimas",
        "Ar tikrai norite ištrinti pasirinktą užduotį?"
    );

    if (answer != QMessageBox::Yes)
        return;

    QString error;

    if (!homeworkService.deleteHomework(
            currentUser->getProfileId(), homeworkId, &error)) {
        QMessageBox::critical(this, "Klaida", error);
        return;
    }

    teacherStatusLabel->setText("Namų darbas ištrintas.");
    refreshTeacherHomework();
}
