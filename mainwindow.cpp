#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , lineIndex(0)
    , charIndex(0)
{
    ui->setupUi(this);

    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartTraining);
    connect(ui->restartButton, &QPushButton::clicked, this, &MainWindow::onRestartTraining);
    connect(ui->returnButton, &QPushButton::clicked, this, &MainWindow::onReturnToMain);
    connect(ui->restartButtonResults, &QPushButton::clicked, this, &MainWindow::onRestartTraining);
    connect(ui->returnButtonResults, &QPushButton::clicked, this, &MainWindow::onReturnToMain);
    connect(ui->nextButton, &QPushButton::clicked, this, &MainWindow::onNextCharacter);
    connect(ui->lessonCombo, &QComboBox::currentTextChanged, this, &MainWindow::onLessonChanged);
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::onExit);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onAbout);

    onLessonChanged(ui->lessonCombo->currentText());
    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadLesson(const QString &text)
{
    fullText = text;
    lines = fullText.split('\n', Qt::SkipEmptyParts);
    resetPosition();
}

void MainWindow::resetPosition()
{
    lineIndex = 0;
    charIndex = 0;
    updateTrainingDisplay();
}

void MainWindow::updateTrainingDisplay()
{
    if (lines.isEmpty()) {
        ui->previousLineLabel->setText(tr("No lines"));
        ui->currentLineLabel->clear();
        ui->passedLabel->clear();
        ui->remainingLabel->clear();
        return;
    }

    int prevIndex = lineIndex - 1;
    if (prevIndex >= 0 && prevIndex < lines.size()) {
        ui->previousLineLabel->setText(lines[prevIndex]);
    } else {
        ui->previousLineLabel->setText(tr("(no previous line)"));
    }

    QString currentLine = lines[lineIndex];
    ui->currentLineLabel->setText(currentLine);

    QString passed = currentLine.left(charIndex);
    QString remaining = currentLine.mid(charIndex);
    ui->passedLabel->setText(passed);
    ui->remainingLabel->setText(remaining);
}

void MainWindow::onLessonChanged(const QString &text)
{
    loadLesson(text);
    ui->startButton->setEnabled(true);
}

void MainWindow::onStartTraining()
{
    ui->stackedWidget->setCurrentIndex(1);
    updateTrainingDisplay();
}

void MainWindow::onRestartTraining()
{
    resetPosition();
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::onReturnToMain()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::onNextCharacter()
{
    if (lines.isEmpty()) return;

    int lineLen = lines[lineIndex].size();
    if (charIndex < lineLen) {
        charIndex++;
        if (charIndex == lineLen) {
            if (lineIndex + 1 < lines.size()) {
                lineIndex++;
                charIndex = 0;
            }
        }
        updateTrainingDisplay();
    } else {
        if (lineIndex + 1 < lines.size()) {
            lineIndex++;
            charIndex = 0;
            updateTrainingDisplay();
        } else {
            QMessageBox::information(this, tr("Finished"), tr("You have completed the lesson!"));
        }
    }
}

void MainWindow::onExit()
{
    close();
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, tr("About Typing Trainer"),
                       tr("Typing Trainer\nVersion 1.0\n\nA typing practice application."));
}
