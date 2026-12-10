#ifndef DIGITFILTER_H
#define DIGITFILTER_H

#include <QObject>

// Фильтр ввода «только цифры» для QLineEdit.
// Q_OBJECT появился вместе с собственным сигналом inputBlocked:
// само переопределение eventFilter() макроса не требует (ЛР4/ЛР5),
// а сигнал без MOC не работает (ЛР1/ЛР6).
class DigitFilter : public QObject
{
    Q_OBJECT

public:
    explicit DigitFilter(QObject *parent = nullptr);

    // Перехват событий ДО того, как они дойдут до наблюдаемого виджета.
    bool eventFilter(QObject *watched, QEvent *event) override;

signals:
    // Окно подписывается, чтобы показать причину блокировки в статусе/логе.
    void inputBlocked(const QString &reason);

private:
    static bool isDigitsOnly(const QString &s);
};

#endif // DIGITFILTER_H
