#include "DashboardPage.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QDebug>

#include "Views/Common/StatCard.h"

DashboardPage::DashboardPage(
    IGradeService& gradeService,
    IAttendanceService& attendanceService,
    ICatalogService& catalogService,
    QWidget* parent
)
    : QWidget(parent),
      gradeService(gradeService),
      attendanceService(attendanceService),
      catalogService(catalogService)
{
    setupUI();
}

void DashboardPage::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);

    QLabel* welcomeLabel = new QLabel("Sveiki atvykę!");
    welcomeLabel->setObjectName("welcomeLabel");

    classNameLabel = new QLabel("Klasė: -");

    averageGradeCard = new StatCard("Vidutinis pažymys", this);
    gradeCountCard = new StatCard("Pažymių skaičius", this);
    attendanceCard = new StatCard("Lankomumas", this);
    missedLessonsCard = new StatCard("Praleistos pamokos", this);

    QGridLayout* statsLayout = new QGridLayout();
    statsLayout->setSpacing(15);
    statsLayout->addWidget(averageGradeCard, 0, 0);
    statsLayout->addWidget(gradeCountCard, 0, 1);
    statsLayout->addWidget(attendanceCard, 1, 0);
    statsLayout->addWidget(missedLessonsCard, 1, 1);

    layout->addWidget(welcomeLabel);
    layout->addWidget(classNameLabel);
    layout->addSpacing(15);
    layout->addLayout(statsLayout);
    layout->addStretch();
}

void DashboardPage::setUser(const UserPtr& user)
{
    if (!user) {
        showEmpty("Klasė: -");
        return;
    }

    switch (user->role()) {
    case Role::Student:
        showStudent(*user);
        break;

    case Role::Teacher:
        showEmpty("Mokytojo skydelis");
        break;

    case Role::Guest:
        showEmpty("Svečias");
        break;
    }
}

void DashboardPage::showEmpty(const QString& caption)
{
    averageGradeCard->setValue("-");
    gradeCountCard->setValue("-");
    attendanceCard->setValue("-");
    missedLessonsCard->setValue("-");
    classNameLabel->setText(caption);
}

void DashboardPage::showStudent(const User& user)
{
    QString error;

    double averageGrade = 0.0;
    int gradeCount = 0;

    if (gradeService.getSummary(user.getProfileId(),
                                averageGrade, gradeCount, &error)) {
        averageGradeCard->setValue(QString::number(averageGrade, 'f', 2));
        gradeCountCard->setValue(QString::number(gradeCount));
    }
    else {
        averageGradeCard->setValue("-");
        gradeCountCard->setValue("-");
        qDebug() << "Pažymių klaida" << error;
    }

    AttendanceSummary summary;

    if (attendanceService.getSummary(user.getProfileId(), summary, &error)) {
        attendanceCard->setValue(
            QString::number(summary.attendancePercentage, 'f', 1) + "%");
        missedLessonsCard->setValue(QString::number(summary.missedLessons));
    }
    else {
        attendanceCard->setValue("-");
        missedLessonsCard->setValue("-");
        qDebug() << "Lankomumo klaida:" << error;
    }

    QString className;

    if (catalogService.getStudentClassName(
            user.getProfileId(), className, &error)) {
        classNameLabel->setText(
            className.isEmpty() ? "Klasė nepriskirta"
                                : "Klasė: " + className);
    }
    else {
        classNameLabel->setText("Klasė: -");
    }
}
