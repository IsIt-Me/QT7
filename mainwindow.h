#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class QLineEdit;
class QPlainTextEdit;
class QLabel;
class QPushButton;
class QCheckBox;
class QVBoxLayout;
class QHBoxLayout;
class DigitFilter;
class HotkeyFilter;

class MainWindow : public QWidget
{
    Q_OBJECT   // слоты действий + хоткеи

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    // Диспетчер СВОЕГО объекта: демонстрирует отличие event() от фильтра.
    bool event(QEvent *e) override;
    // Третья семантика: accept/ignore вместо возврата фильтра.
    void closeEvent(QCloseEvent *e) override;

private slots:
    void onSave();          // Ctrl+S
    void onNew();           // Ctrl+N
    void onFind();          // Ctrl+F
    void toggleFilter(bool on);

private:
    void setupUi();
    void log(const QString &line);

    QLineEdit      *m_digitEdit;
    QLineEdit      *m_plainEdit;
    QPlainTextEdit *m_log;
    QLabel         *m_status;
    QCheckBox      *m_filterCheck;
    QPushButton    *m_saveBtn;
    QPushButton    *m_newBtn;
    QPushButton    *m_findBtn;

    DigitFilter  *m_digitFilter;
    HotkeyFilter *m_hotkeyFilter;

    QVBoxLayout *m_rootLayout;
    QHBoxLayout *m_fieldRow;
    QHBoxLayout *m_btnRow;

    int m_blockedCount = 0;
};

#endif // MAINWINDOW_H
