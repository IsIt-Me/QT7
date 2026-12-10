#include "digitfilter.h"

#include <QClipboard>
#include <QDebug>
#include <QEvent>
#include <QGuiApplication>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QKeySequence>
#include <QMouseEvent>

DigitFilter::DigitFilter(QObject *parent)
    : QObject(parent)
{
    qDebug() << "[CREATE] DigitFilter";
}

bool DigitFilter::isDigitsOnly(const QString &s)
{
    if (s.isEmpty())
        return false;
    for (const QChar &c : s) {
        if (!c.isDigit())
            return false;
    }
    return true;
}

bool DigitFilter::eventFilter(QObject *watched, QEvent *event)
{
    // --- Клавиатура: основная валидация ---
    if (event->type() == QEvent::KeyPress) {
        // QEvent НЕ QObject: приведение только static_cast после проверки type().
        auto *ke = static_cast<QKeyEvent*>(event);
        const int key = ke->key();
        const Qt::KeyboardModifiers mods = ke->modifiers();
        const QString text = ke->text();

        // 1. Служебные клавиши пропускаем ПО КОДУ, не глядя на text():
        //    иначе Backspace/стрелки (text() пуст) были бы заблокированы.
        switch (key) {
        case Qt::Key_Backspace:
        case Qt::Key_Delete:
        case Qt::Key_Left:
        case Qt::Key_Right:
        case Qt::Key_Home:
        case Qt::Key_End:
        case Qt::Key_Tab:
        case Qt::Key_Backtab:
        case Qt::Key_Return:
        case Qt::Key_Enter:
        case Qt::Key_Escape:
            return false;                      // пропустить: стандартное поведение
        }

        if (ke->matches(QKeySequence::Paste)
            || ((mods & Qt::ShiftModifier) && key == Qt::Key_Insert)) {
            const QString clip = QGuiApplication::clipboard()->text();
            if (clip.isEmpty() || isDigitsOnly(clip))
                return false;
            emit inputBlocked(QStringLiteral("вставка из буфера: «%1»").arg(clip));
            return true;
        }
        if (text.isEmpty() || ke->matches(QKeySequence::SelectAll)
            || ke->matches(QKeySequence::Copy) || ke->matches(QKeySequence::Cut)
            || ke->matches(QKeySequence::Undo) || ke->matches(QKeySequence::Redo))
            return false;

        // 3. Символы: только цифры.
        if (isDigitsOnly(text))
            return false;                      // цифра - пропускаем в поле

        // 4. Всё остальное (буквы, знаки, пробел) - блокируем.
        emit inputBlocked(text.isEmpty() ? QStringLiteral("клавиша код %1").arg(key)
                                         : QStringLiteral("символ «%1»").arg(text));
        return true;                           // съесть: символ в поле не попадёт
    }

    if (event->type() == QEvent::InputMethod) {
        const auto *input = static_cast<QInputMethodEvent *>(event);
        const QString text = input->commitString();
        if (!text.isEmpty() && !isDigitsOnly(text)) {
            emit inputBlocked(QStringLiteral("ввод: «%1»").arg(text));
            return true;
        }
    }

    // --- Мышь: наблюдаем, но НЕ ломаем поведение ---
    if (event->type() == QEvent::MouseButtonPress) {
        auto *me = static_cast<QMouseEvent*>(event);
        qDebug() << "[MOUSE] press на" << watched->objectName()
                 << "в" << me->position().toPoint() << "кнопка:" << me->button();
        return false;                          // пропустить: каретка/выделение работают
    }

    // --- Каналы, обходящие клавиатуру: закрываем ---
    if (event->type() == QEvent::ContextMenu) {
        emit inputBlocked(QStringLiteral("контекстное меню (обход валидации)"));
        return true;                           // меню не покажем: там непроверенная вставка
    }
    if (event->type() == QEvent::Drop) {
        emit inputBlocked(QStringLiteral("drag&drop (обход валидации)"));
        return true;
    }

    // Всё прочее (Paint, Focus, KeyRelease...) - пропускаем без изменений.
    return QObject::eventFilter(watched, event);
}
