#include "StatCard.h"

#include <QVBoxLayout>
#include <QLabel>

StatCard::StatCard(const QString& title, QWidget* parent)
    : QFrame(parent),
      valueLabel(new QLabel("-", this))
{
    setObjectName("dashboardCard");

    QVBoxLayout* layout = new QVBoxLayout(this);

    QLabel* titleLabel = new QLabel(title, this);
    valueLabel->setObjectName("dashboardValue");

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);
}

void StatCard::setValue(const QString& value)
{
    valueLabel->setText(value);
}
