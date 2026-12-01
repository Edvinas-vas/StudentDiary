#pragma once

#include <QFrame>

class QLabel;

// Карточка статистики: заголовок + крупное значение
class StatCard : public QFrame
{
    Q_OBJECT

public:
    explicit StatCard(const QString& title, QWidget* parent = nullptr);

    void setValue(const QString& value);

private:
    QLabel* valueLabel;
};
