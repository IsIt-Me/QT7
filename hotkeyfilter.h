#ifndef HOTKEYFILTER_H
#define HOTKEYFILTER_H

#include <QObject>

// Фильтр на qApp: видит события ВСЕХ объектов раньше всех.
// Ловит Ctrl+F на уровне приложения (независимо от фокуса).
// Q_OBJECT - из-за собственного сигнала findRequested.
class HotkeyFilter : public QObject
{
    Q_OBJECT

public:
    explicit HotkeyFilter(QObject *parent = nullptr);

    bool eventFilter(QObject *watched, QEvent *event) override;

signals:
    void findRequested();
};

#endif // HOTKEYFILTER_H
