#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLessonChanged(const QString &text);
    void onStartTraining();
    void onRestartTraining();
    void onReturnToMain();
    void onNextCharacter();
    void onExit();
    void onAbout();

private:
    Ui::MainWindow *ui;
    QString fullText;
    QStringList lines;
    int lineIndex;
    int charIndex;

    void loadLesson(const QString &text);
    void updateTrainingDisplay();
    void resetPosition();
};

#endif
