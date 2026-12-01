#include "ClassSubjectSelector.h"

#include <QFormLayout>
#include <QComboBox>

ClassSubjectSelector::ClassSubjectSelector(
    ICatalogService& catalog,
    bool withStudents,
    QWidget* parent
)
    : QWidget(parent),
      catalog(catalog),
      classComboBox(new QComboBox(this)),
      studentComboBox(withStudents ? new QComboBox(this) : nullptr),
      subjectComboBox(new QComboBox(this))
{
    QFormLayout* form = new QFormLayout(this);
    form->setContentsMargins(0, 0, 0, 0);

    form->addRow("Klasė:", classComboBox);

    if (studentComboBox)
        form->addRow("Mokinys:", studentComboBox);

    form->addRow("Dalykas:", subjectComboBox);

    connect(
        classComboBox,
        QOverload<int>::of(&QComboBox::currentIndexChanged),
        this,
        [this](int) {
            loadStudents();
            loadSubjects();
        }
    );
}

void ClassSubjectSelector::setTeacher(int newTeacherId)
{
    teacherId = newTeacherId;

    classComboBox->clear();

    QList<ClassRecord> classes;
    QString error;

    if (!catalog.getTeacherClasses(teacherId, classes, &error)) {
        emit errorOccurred("Klaida: " + error);
        return;
    }

    for (const ClassRecord& record : classes)
        classComboBox->addItem(record.name, record.id);

    if (classes.isEmpty())
        emit errorOccurred("Jums dar nėra priskirtų klasių.");
}

int ClassSubjectSelector::classId() const
{
    return classComboBox->currentData().toInt();
}

int ClassSubjectSelector::studentId() const
{
    return studentComboBox ? studentComboBox->currentData().toInt() : -1;
}

int ClassSubjectSelector::subjectId() const
{
    return subjectComboBox->currentData().toInt();
}

void ClassSubjectSelector::loadStudents()
{
    if (!studentComboBox)
        return;

    studentComboBox->clear();

    if (classId() <= 0)
        return;

    QList<StudentRecord> students;
    QString error;

    if (!catalog.getStudentsByClass(classId(), students, &error)) {
        emit errorOccurred("Klaida: " + error);
        return;
    }

    for (const StudentRecord& student : students)
        studentComboBox->addItem(student.fullName(), student.id);
}

void ClassSubjectSelector::loadSubjects()
{
    subjectComboBox->clear();

    if (classId() <= 0)
        return;

    QList<SubjectRecord> subjects;
    QString error;

    if (!catalog.getTeacherSubjects(teacherId, classId(), subjects, &error)) {
        emit errorOccurred("Klaida: " + error);
        return;
    }

    for (const SubjectRecord& subject : subjects)
        subjectComboBox->addItem(subject.name, subject.id);
}
